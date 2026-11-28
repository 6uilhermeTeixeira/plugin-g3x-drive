#include "Engine.hpp"
#include <algorithm>
#include <cmath>
namespace g3x {
void Engine::prepare(double sampleRate,int,int) noexcept {
 rate_=std::isfinite(sampleRate)?std::clamp(sampleRate,8000.0,192000.0):48000.0;
 constexpr double pi=3.14159265358979323846;
 double total=0.0;
 for(std::size_t i=0;i<downsampleCoeffs_.size();++i){
   const double x=static_cast<double>(i)-8.0;
   const double ideal=std::abs(x)<1.0e-12?0.125:std::sin(0.25*pi*x)/(pi*x);
   const double window=0.5-0.5*std::cos(2.0*pi*static_cast<double>(i)/16.0);
   downsampleCoeffs_[i]=static_cast<float>(ideal*window);
   total+=downsampleCoeffs_[i];
 }
 for(auto& coefficient:downsampleCoeffs_)
   coefficient=static_cast<float>(coefficient/total);
 reset();
}
void Engine::reset() noexcept {
 previous_.fill(0);toneState_.fill(0);driveSmooth_=0;delayCursor_=0;
 oversampledCursor_.fill(0);
 for(auto& history:oversampledHistory_)history.fill(0.0F);
 for(auto& delay:wetDelay_)delay.fill(0.0F);
 for(auto& delay:dryDelay_)delay.fill(0.0F);
}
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
     const float delayedDry=dryDelay_[c][delayCursor_];
     dryDelay_[c][delayCursor_]=dry;
     float wet=dry;
     if(driveSmooth_>0.00001) {
       const auto amount=static_cast<float>(driveSmooth_);
       if(high) {
         constexpr int oversamplingFactor = 4;
         for (int phase = 1; phase <= oversamplingFactor; ++phase) {
           const float fraction = static_cast<float>(phase) / oversamplingFactor;
           const float interpolated = previous_[c] + (dry - previous_[c]) * fraction;
           const auto cursor=oversampledCursor_[c];
           oversampledHistory_[c][cursor]=saturate(interpolated,amount);
           float filtered=0.0F;
           for(std::size_t tap=0;tap<downsampleCoeffs_.size();++tap){
             const auto index=(cursor+downsampleCoeffs_.size()-tap)%downsampleCoeffs_.size();
             filtered+=oversampledHistory_[c][index]*downsampleCoeffs_[tap];
           }
           oversampledCursor_[c]=(cursor+1)%downsampleCoeffs_.size();
           if(phase==oversamplingFactor)wet=filtered;
         }
       } else {
         wet=saturate(dry,amount);
       }
       if(!high){
         const float delayed=wetDelay_[c][delayCursor_];
         wetDelay_[c][delayCursor_]=wet;
         wet=delayed;
       }
       toneState_[c]+=coeff*(wet-toneState_[c]);
       wet=wet+(toneValue<0 ? toneValue*(wet-toneState_[c]) : toneValue*(wet-toneState_[c])*0.35F);
     } else {
       const float delayed=wetDelay_[c][delayCursor_];
       wetDelay_[c][delayCursor_]=dry;
       wet=delayed;
     }
     previous_[c]=dry;
     const float result=params_[bypass]>0.5F?delayedDry:(delayedDry*(1.0F-mixValue)+wet*mixValue)*outGain;
     ch[c][i]=std::isfinite(result)?result:0.0F;
   }
   delayCursor_=(delayCursor_+1)%2;
 }
}
}
