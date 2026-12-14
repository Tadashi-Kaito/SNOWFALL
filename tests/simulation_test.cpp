#include "snowfall/simulation.hpp"
#include <cassert>
int main(){
 snowfall::Config cfg;cfg.particleCount=128;
 snowfall::Simulation sim(cfg);snowfall::CameraSample cam{};
 sim.update(cam,1.0f/60.0f);assert(sim.initialized());assert(sim.particles().size()==128);
 float z0=sim.particles()[0].worldPosition.z;
 sim.update(cam,1.0f/30.0f);assert(sim.particles()[0].worldPosition.z<z0);
 cam.position.x=1000;sim.update(cam,1.0f/60.0f);assert(sim.initialized());
}
