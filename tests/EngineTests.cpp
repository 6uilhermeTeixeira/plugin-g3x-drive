#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main(){
 g3x::Engine e;e.prepare(48000,512,2);
 std::array<float,g3x::paramCount> p{};p[g3x::mix]=1;e.setParameters(p);
 std::vector<float> a(1024,0.25F),b(1024,-0.25F);
 float* ch[]{a.data(),b.data()};e.process(ch,2,1024);
 if(std::abs(a[0])>1.0e-7F||std::abs(b[0])>1.0e-7F)return 1;
 if(std::abs(a[2]-0.25F)>1.0e-6F||std::abs(b[2]+0.25F)>1.0e-6F)return 1;
 e.reset();p[g3x::drive]=10;p[g3x::quality]=1;e.setParameters(p);
 e.process(ch,2,1024);
 for(auto v:a)if(!std::isfinite(v))return 2;
 if(std::abs(a.back()-0.25F)<0.05F)return 3;
 auto aliasEnergy=[](float quality){
  g3x::Engine engine;engine.prepare(48000,512,2);
  std::array<float,g3x::paramCount> parameters{};
  parameters[g3x::drive]=10;parameters[g3x::mix]=1;parameters[g3x::quality]=quality;
  engine.setParameters(parameters);
  std::vector<float> signal(7200);
  for(std::size_t i=0;i<signal.size();++i)
   signal[i]=0.6F*std::sin(2.0*3.14159265358979323846*10000.0*static_cast<double>(i)/48000.0);
  float* mono[]{signal.data()};engine.process(mono,1,static_cast<int>(signal.size()));
  double real=0,imaginary=0;
  for(int i=1200;i<6000;++i){
   const double angle=2.0*3.14159265358979323846*2000.0*static_cast<double>(i)/48000.0;
   real+=signal[static_cast<std::size_t>(i)]*std::cos(angle);
   imaginary-=signal[static_cast<std::size_t>(i)]*std::sin(angle);
  }
  return std::hypot(real,imaginary);
 };
 const double normalAlias=aliasEnergy(0),highAlias=aliasEnergy(1);
 if(!(normalAlias>1.0e-3&&highAlias<normalAlias*0.35))return 4;
 return 0;
}
