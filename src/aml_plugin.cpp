#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cmath>
#include <vector>

#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/base/Timer.h>
#include <aml-psdk/game_sa/entity/Camera.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>
#include <aml-psdk/renderware/RwRender.h>
#include <aml-psdk/renderware/RwImage.h>
#include <aml-psdk/renderware/RwRaster.h>
#include <aml-psdk/renderware/RwTexture.h>

#include "snowfall/simulation.hpp"

namespace {
snowfall::Simulation* gSimulation = nullptr;
::Config* gIni = nullptr;
std::vector<RwIm3DVertex> gVertices;
std::vector<RwImVertexIndex> gIndices;
RwTexture* gSnowTexture = nullptr;
bool gTextureAttempted = false;

bool LoadSnowTexture() {
    if (gTextureAttempted) return gSnowTexture != nullptr;
    gTextureAttempted = true;
    if (!aml) return false;
    const char* root = aml->GetInternalModsPath();
    if (!root || !root[0]) return false;
    char path[512];
    std::snprintf(path, sizeof(path), "%s/DamzMods/Snowfall/Textures/snowflake.png", root);
    RwImage* image = RtPNGImageRead(path);
    if (!image) return false;
    RwRaster* raster = RwRasterCreate(image->width, image->height, 32,
                                     rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
    if (!raster || !RwRasterSetFromImage(raster, image)) {
        if (raster) RwRasterDestroy(raster);
        RwImageDestroy(image);
        return false;
    }
    gSnowTexture = RwTextureCreate(raster);
    RwImageDestroy(image);
    if (!gSnowTexture) {
        RwRasterDestroy(raster);
        return false;
    }
    RwTextureSetAddressing(gSnowTexture, rwTEXTUREADDRESSCLAMP);
    return true;
}

snowfall::Vec3 ToVec3(const CVector& v) {
    return {v.x, v.y, v.z};
}

snowfall::Config LoadConfig() {
    snowfall::Config c;
    if (!gIni) {
        gIni = new ::Config("DamzSnowfall.ini");
        gIni->Init();
    }
    c.particleCount = static_cast<std::uint32_t>(
        std::clamp(gIni->GetInt("ParticleCount", 450, "Snowfall"), 80, 1400));
    c.particleSize = std::clamp(gIni->GetFloat("ParticleSize", 0.075f, "Snowfall"), 0.025f, 0.22f);
    c.fallSpeed = std::clamp(gIni->GetFloat("FallSpeed", 2.2f, "Snowfall"), 0.25f, 8.0f);
    const float wind = std::clamp(gIni->GetFloat("WindStrength", 0.35f, "Snowfall"), 0.0f, 4.0f);
    c.wind = {wind, 0.0f, 0.0f};
    return c;
}

void SetState(RwRenderState state, std::uintptr_t value) {
    RwRenderStateSet(state, reinterpret_cast<void*>(value));
}

void DrawSnow(const snowfall::CameraSample& camera) {
    if (!gSimulation || !LoadSnowTexture()) return;
    const auto& particles = gSimulation->particles();
    if (particles.empty()) return;

    // Four vertices and six indices per particle; reserve once to avoid per-frame allocation.
    const std::size_t count = particles.size();
    gVertices.resize(count * 4);
    gIndices.resize(count * 6);

    for (std::size_t i = 0; i < count; ++i) {
        const auto& p = particles[i];
        float rx = 1.0f, uy = 0.0f;
        const float vx = p.apparentVelocity.x * camera.right.x +
                         p.apparentVelocity.y * camera.right.y +
                         p.apparentVelocity.z * camera.right.z;
        const float vy = p.apparentVelocity.x * camera.up.x +
                         p.apparentVelocity.y * camera.up.y +
                         p.apparentVelocity.z * camera.up.z;
        const float vlen = std::sqrt(vx * vx + vy * vy);
        if (vlen > 0.001f) { rx = vx / vlen; uy = vy / vlen; }
        const float halfW = p.size * 0.5f;
        const float halfH = halfW + std::min(p.streakLength, 0.65f);
        const float ax = camera.right.x * rx + camera.up.x * uy;
        const float ay = camera.right.y * rx + camera.up.y * uy;
        const float az = camera.right.z * rx + camera.up.z * uy;
        const float bx = -camera.right.x * uy + camera.up.x * rx;
        const float by = -camera.right.y * uy + camera.up.y * rx;
        const float bz = -camera.right.z * uy + camera.up.z * rx;
        const float x = p.worldPosition.x, y = p.worldPosition.y, z = p.worldPosition.z;
        const float alpha = std::clamp(220.0f - p.streakLength * 80.0f, 100.0f, 220.0f);
        const std::size_t v = i * 4, k = i * 6;
        const float px[4] = {-halfW, halfW, halfW, -halfW};
        const float py[4] = {-halfH, -halfH, halfH, halfH};
        for (int j = 0; j < 4; ++j) {
            auto& out = gVertices[v + j];
            out.x = x + ax * px[j] + bx * py[j];
            out.y = y + ay * px[j] + by * py[j];
            out.z = z + az * px[j] + bz * py[j];
            out.normal.x = camera.forward.x;
            out.normal.y = camera.forward.y;
            out.normal.z = camera.forward.z;
            out.r = 238; out.g = 244; out.b = 255; out.a = static_cast<unsigned char>(alpha);
            out.u = (j == 1 || j == 2) ? 1.0f : 0.0f;
            out.v = (j >= 2) ? 1.0f : 0.0f;
        }
        gIndices[k + 0] = static_cast<RwImVertexIndex>(v + 0);
        gIndices[k + 1] = static_cast<RwImVertexIndex>(v + 1);
        gIndices[k + 2] = static_cast<RwImVertexIndex>(v + 2);
        gIndices[k + 3] = static_cast<RwImVertexIndex>(v + 0);
        gIndices[k + 4] = static_cast<RwImVertexIndex>(v + 2);
        gIndices[k + 5] = static_cast<RwImVertexIndex>(v + 3);
    }

    void* oldRaster = nullptr;
    void* oldSrcBlend = nullptr;
    void* oldDstBlend = nullptr;
    void* oldAlpha = nullptr;
    void* oldZWrite = nullptr;
    void* oldZTest = nullptr;
    RwRenderStateGet(rwRENDERSTATETEXTURERASTER, &oldRaster);
    RwRenderStateGet(rwRENDERSTATESRCBLEND, &oldSrcBlend);
    RwRenderStateGet(rwRENDERSTATEDESTBLEND, &oldDstBlend);
    RwRenderStateGet(rwRENDERSTATEVERTEXALPHAENABLE, &oldAlpha);
    RwRenderStateGet(rwRENDERSTATEZWRITEENABLE, &oldZWrite);
    RwRenderStateGet(rwRENDERSTATEZTESTENABLE, &oldZTest);

    SetState(rwRENDERSTATETEXTURERASTER, reinterpret_cast<std::uintptr_t>(gSnowTexture->raster));
    SetState(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
    SetState(rwRENDERSTATEDESTBLEND, rwBLENDINVSRCALPHA);
    SetState(rwRENDERSTATEVERTEXALPHAENABLE, 1);
    SetState(rwRENDERSTATEZWRITEENABLE, 0);
    SetState(rwRENDERSTATEZTESTENABLE, 1);

    if (RwIm3DTransform(gVertices.data(), static_cast<RwUInt32>(gVertices.size()),
                        nullptr, rwIM3D_VERTEXXYZ | rwIM3D_VERTEXRGBA | rwIM3D_VERTEXUV)) {
        RwIm3DRenderIndexedPrimitive(rwPRIMTYPETRILIST, gIndices.data(),
                                     static_cast<RwInt32>(gIndices.size()));
        RwIm3DEnd();
    }

    RwRenderStateSet(rwRENDERSTATETEXTURERASTER, oldRaster);
    RwRenderStateSet(rwRENDERSTATESRCBLEND, oldSrcBlend);
    RwRenderStateSet(rwRENDERSTATEDESTBLEND, oldDstBlend);
    RwRenderStateSet(rwRENDERSTATEVERTEXALPHAENABLE, oldAlpha);
    RwRenderStateSet(rwRENDERSTATEZWRITEENABLE, oldZWrite);
    RwRenderStateSet(rwRENDERSTATEZTESTENABLE, oldZTest);
}

void UpdateSnowfall() {
    CCamera& camera = TheCamera;
    CPlayerPed* player = FindPlayerPed(-1);
    if (!player || player->GetInterior() != 0) return;

    snowfall::CameraSample sample;
    sample.position = ToVec3(camera.GetPosition());
    sample.right = ToVec3(camera.GetRight());
    sample.forward = ToVec3(camera.GetForward());
    sample.up = ToVec3(camera.GetUp());

    if (!gSimulation) {
        const snowfall::Config config = LoadConfig();
        gSimulation = new snowfall::Simulation(config);
    }
    gSimulation->update(sample, CTimer::GetTimeStepInSeconds());
    DrawSnow(sample);
}
}

MYMOD(net.damz.snowfall, Damz Snowfall, 0.2, Damz)

ON_MOD_LOAD() {
    if (logger) logger->SetTag("Damz Snowfall");
    Events::renderEffectsEvent += []() { UpdateSnowfall(); };
}
