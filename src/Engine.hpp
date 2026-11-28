#pragma once
#include <array>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
 void prepare(double sampleRate,int maxBlockSize,int channels) noexcept;
 void reset() noexcept;
 void setParameters(const std::array<float,paramCount>& v) noexcept { params_=v; }
 void process(float* const* channels,int count,int samples) noexcept;
 int latencySamples() const noexcept { return 0; }
private:
 static float saturate(float x,float drive) noexcept;
 std::array<float,paramCount> params_{};
 std::array<float,2> previous_{}, toneState_{};
 double rate_{48000.0}, driveSmooth_{};
};
}
