#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main(){
 g3x::Engine e;e.prepare(48000,512,2);
 std::array<float,g3x::paramCount> p{};p[g3x::mix]=1;e.setParameters(p);
 std::vector<float> a(1024,0.25F),b(1024,-0.25F);
 float* ch[]{a.data(),b.data()};e.process(ch,2,1024);
 if(a[0]!=0.25F||b[0]!=-0.25F)return 1;
 e.reset();p[g3x::drive]=10;p[g3x::quality]=1;e.setParameters(p);
 e.process(ch,2,1024);
 for(auto v:a)if(!std::isfinite(v))return 2;
 if(std::abs(a.back()-0.25F)<0.05F)return 3;
 return 0;
}
