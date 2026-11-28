#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
void Engine::prepare(double sampleRate,int,int) noexcept {
 rate_=std::isfinite(sampleRate)?std::clamp(sampleRate,8000.0,192000.0):48000.0;
 reset();
}
void Engine::reset() noexcept { previous_.fill(0);toneState_.fill(0);driveSmooth_=0; }
float Engine::saturate(float x,float amount) noexcept {
 const float gain=1.0F+amount*2.0F;
 return std::tanh(x*gain)/std::tanh(gain);
}
void Engine::process(float* const* ch,int count,int samples) noexcept {
 if(!ch||samples<=0)return;
 count=std::clamp(count,0,2);
 const float mixValue=std::clamp(params_[mix],0.0F,1.0F);
 const float outGain=std::pow(10.0F,std::clamp(params_[outputDb],-24.0F,12.0F)/20.0F);
 const float toneValue=std::clamp(params_[tone],-1.0F,1.0F);
 const float cutoff=1000.0F+7000.0F*(toneValue+1.0F)*0.5F;
 const float coeff=1.0F-std::exp(-6.2831853F*cutoff/static_cast<float>(rate_));
 const float smooth=1.0F-std::exp(-1.0F/static_cast<float>(rate_*0.01));
 const bool high=params_[quality]>0.5F;
 for(int i=0;i<samples;++i) {
   driveSmooth_+=smooth*(std::clamp(params_[drive],0.0F,10.0F)-driveSmooth_);
   for(int c=0;c<count;++c) {
     if(!ch[c])continue;
     const float dry=std::isfinite(ch[c][i])?ch[c][i]:0.0F;
     float wet=dry;
     if(driveSmooth_>0.00001) {
       const auto amount=static_cast<float>(driveSmooth_);
       if(high) {
         const float mid=(previous_[c]+dry)*0.5F;
         wet=(saturate(mid,amount)+saturate(dry,amount))*0.5F;
       } else wet=saturate(dry,amount);
       toneState_[c]+=coeff*(wet-toneState_[c]);
       wet=wet+(toneValue<0 ? toneValue*(wet-toneState_[c]) : toneValue*(wet-toneState_[c])*0.35F);
     }
     previous_[c]=dry;
     const float result=params_[bypass]>0.5F?dry:(dry*(1.0F-mixValue)+wet*mixValue)*outGain;
     ch[c][i]=std::isfinite(result)?result:0.0F;
   }
 }
}
}
