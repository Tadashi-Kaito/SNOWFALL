#include <mod/amlmod.h>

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
    CCamera* camera = TheCamera;
    CPlayerPed* player = FindPlayerPed(-1);
    if (!camera || !player || player->GetInterior() != 0) {
        return;
    }

    snowfall::CameraSample sample;
    sample.position = ToVec3(camera->GetPosition());
    sample.right = ToVec3(camera->GetRight());
    sample.forward = ToVec3(camera->GetForward());
    sample.up = ToVec3(camera->GetUp());

    if (!gSimulation) {
        snowfall::Config config;
        gSimulation = new snowfall::Simulation(config);
    }

    // PSDK exposes the game's timestep in seconds. The portable simulation
    // clamps large steps and handles camera teleports before integrating.
    gSimulation->update(sample, CTimer::GetTimeStepInSeconds());
}
}

MYMOD(net.damz.snowfall, Damz Snowfall, 0.1, Damz)

ON_MOD_LOAD() {
    logger->SetTag("Damz Snowfall");
    Events::renderEffectsEvent += []() {
        UpdateSnowfall();
    };
}
