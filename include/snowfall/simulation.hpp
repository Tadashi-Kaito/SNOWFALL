#pragma once
#include <cstdint>
#include <vector>
#include "snowfall/math3d.hpp"
namespace snowfall {
struct Config {
 std::uint32_t particleCount{450};
 float particleSize{0.075f}, fallSpeed{2.2f};
 Vec3 wind{0.35f,0,0}, halfExtent{22,22,14};
 float teleportDistance{45}, maxDeltaSeconds{0.10f};
 float streakScale{0.035f}, maxStreakLength{0.65f};
 std::uint32_t seed{0xD4A2u};
};
struct Particle { Vec3 worldPosition{}, apparentVelocity{}; float size{0.075f}, phase{0}, sway{0}, streakLength{0}; };
struct CameraSample {
 Vec3 position{}, right{1,0,0}, forward{0,1,0}, up{0,0,1};
};
class Simulation {
public:
 explicit Simulation(const Config&);
 void reset(const CameraSample&);
 void update(const CameraSample&, float deltaSeconds);
 const std::vector<Particle>& particles() const { return particles_; }
 bool initialized() const { return initialized_; }
private:
 Config config_; std::vector<Particle> particles_; CameraSample previous_{};
 bool initialized_{false}; std::uint32_t rng_;
 std::uint32_t randomU32(); float random01(); Vec3 randomOffset();
 void seedParticle(Particle&,const CameraSample&);
 Vec3 toLocal(const Vec3&,const CameraSample&) const;
 Vec3 fromLocal(const Vec3&,const CameraSample&) const;
 void wrapParticle(Particle&,const CameraSample&);
};
}