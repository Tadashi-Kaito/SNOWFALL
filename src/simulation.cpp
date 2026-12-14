#include "snowfall/simulation.hpp"
#include <algorithm>
#include <cmath>
namespace snowfall {
Simulation::Simulation(const Config& c):config_(c),rng_(c.seed){particles_.resize(config_.particleCount);}
std::uint32_t Simulation::randomU32(){rng_^=rng_<<13;rng_^=rng_>>17;rng_^=rng_<<5;return rng_;}
float Simulation::random01(){return float(randomU32()&0x00FFFFFFu)/16777215.0f;}
Vec3 Simulation::randomOffset(){return {(random01()*2-1)*config_.halfExtent.x,(random01()*2-1)*config_.halfExtent.y,(random01()*2-1)*config_.halfExtent.z};}
Vec3 Simulation::toLocal(const Vec3& w,const CameraSample& c) const {
 Vec3 d=w-c.position;
 return {d.x*c.right.x+d.y*c.right.y+d.z*c.right.z,
 d.x*c.forward.x+d.y*c.forward.y+d.z*c.forward.z,
 d.x*c.up.x+d.y*c.up.y+d.z*c.up.z};
}
Vec3 Simulation::fromLocal(const Vec3& v,const CameraSample& c) const{return c.position+c.right*v.x+c.forward*v.y+c.up*v.z;}
void Simulation::seedParticle(Particle& p,const CameraSample& c){
 p.worldPosition=fromLocal(randomOffset(),c);p.size=config_.particleSize*(0.65f+random01()*0.7f);
 p.phase=random01()*6.2831853f;p.sway=0.15f+random01()*0.5f;
}
void Simulation::reset(const CameraSample& c){for(auto& p:particles_)seedParticle(p,c);previous_=c;initialized_=true;}
void Simulation::wrapParticle(Particle& p,const CameraSample& c){
 Vec3 q=toLocal(p.worldPosition,c);const Vec3 e=config_.halfExtent;
 auto wrap=[](float& v,float h){if(v < -h){v+=2*h;return true;}if(v>h){v-=2*h;return true;}return false;};
 bool moved=wrap(q.x,e.x);moved=wrap(q.y,e.y)||moved;moved=wrap(q.z,e.z)||moved;
 if(moved)p.worldPosition=fromLocal(q,c);
}
void Simulation::update(const CameraSample& c,float dt){
 if(!initialized_){reset(c);return;}
 Vec3 cameraDelta=c.position-previous_.position;
 if(lengthSquared(cameraDelta)>config_.teleportDistance*config_.teleportDistance){reset(c);return;}
 const float frameDt = dt;
 dt=std::max(0.0f,std::min(dt,config_.maxDeltaSeconds));
 if(dt<=0){previous_=c;return;}
 // Camera velocity uses the real frame interval, not the clamped simulation interval.
 // This preserves correct apparent motion after a long frame.
 const Vec3 cameraVelocity = frameDt > 1.0e-5f ? cameraDelta*(1.0f/frameDt) : Vec3{};
 for(auto& p:particles_){p.phase+=dt*(1.2f+p.sway);Vec3 sway=c.right*(std::sin(p.phase)*p.sway);
 const Vec3 worldVelocity=config_.wind+Vec3{0,0,-config_.fallSpeed}+sway;
 p.apparentVelocity=worldVelocity-cameraVelocity;
 p.streakLength=std::min(config_.maxStreakLength,length(p.apparentVelocity)*config_.streakScale);
 p.worldPosition+=worldVelocity*dt;wrapParticle(p,c);}
 previous_=c;
}
}