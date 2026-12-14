#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/base/Timer.h>
#include <aml-psdk/game_sa/entity/Camera.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>

#include "snowfall/simulation.hpp"

namespace {
snowfall::Simulation* gSimulation = nullptr;

snowfall::Vec3 ToVec3(const CVector& v) {
    return {v.x, v.y, v.z};
}

void UpdateSnowfall() {
    // TheCamera is an SDK global-object accessor, not a raw CCamera pointer.
    CCamera& camera = TheCamera;
    CPlayerPed* player = FindPlayerPed(-1);
    if (!player || player->GetInterior() != 0) {
        return;
    }

    snowfall::CameraSample sample;
    sample.position = ToVec3(camera.GetPosition());
    sample.right = ToVec3(camera.GetRight());
    sample.forward = ToVec3(camera.GetForward());
    sample.up = ToVec3(camera.GetUp());

    if (!gSimulation) {
        snowfall::Config config;
        gSimulation = new snowfall::Simulation(config);
    }

    // Game timestep is exposed in frames scaled to 50 FPS; convert to seconds.
    gSimulation->update(sample, CTimer::GetTimeStepInSeconds());
}
}

MYMOD(net.damz.snowfall, Damz Snowfall, 0.1, Damz)

ON_MOD_LOAD() {
    if (logger) {
        logger->SetTag("Damz Snowfall");
    }
    Events::renderEffectsEvent += []() {
        UpdateSnowfall();
    };
}
