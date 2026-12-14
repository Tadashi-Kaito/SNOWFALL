#include "snowfall/simulation.hpp"
#include <cassert>
#include <cmath>

int main() {
    snowfall::Config cfg;
    cfg.particleCount = 128;
    snowfall::Simulation sim(cfg);
    snowfall::CameraSample cam{};

    sim.update(cam, 1.0f/60.0f);
    assert(sim.initialized());
    assert(sim.particles().size() == 128);

    const float z0 = sim.particles()[0].worldPosition.z;
    sim.update(cam, 1.0f/30.0f);
    assert(sim.particles()[0].worldPosition.z < z0);
    assert(sim.particles()[0].streakLength >= 0.0f);

    cam.position.y = 0.5f;
    sim.update(cam, 1.0f/30.0f);
    assert(sim.particles()[0].apparentVelocity.y < 0.0f);

    // A long frame is clamped for particle integration, but camera velocity
    // must still use the real frame duration rather than the clamped duration.
    snowfall::Simulation longFrame(cfg);
    snowfall::CameraSample start{};
    longFrame.update(start, 1.0f/60.0f);
    snowfall::CameraSample moved{};
    moved.position.y = 1.0f;
    longFrame.update(moved, 0.5f);
    const float apparentY = longFrame.particles()[0].apparentVelocity.y;
    assert(apparentY < -1.5f && apparentY > -2.5f);

    cam.position.x = 1000.0f;
    sim.update(cam, 1.0f/60.0f);
    assert(sim.initialized());
}
