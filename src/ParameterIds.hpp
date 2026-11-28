#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  drive = 0,
  tone = 1,
  mix = 2,
  outputDb = 3,
  quality = 4,
  bypass = 5,
  paramCount = 6
};
inline constexpr std::array<const char*, paramCount> paramIds{"drive", "tone", "mix", "outputDb", "quality", "bypass"};
}
