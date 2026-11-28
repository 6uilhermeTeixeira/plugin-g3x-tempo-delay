#pragma once
#include <array>
#include <cstddef>
namespace g3x {
enum ParamIndex : std::size_t {
  timeMs = 0,
  sync = 1,
  division = 2,
  feedback = 3,
  mode = 4,
  lowCutHz = 5,
  highCutHz = 6,
  modRateHz = 7,
  modDepth = 8,
  mix = 9,
  outputDb = 10,
  bypass = 11,
  paramCount = 12
};
inline constexpr std::array<const char*, paramCount> paramIds{"timeMs", "sync", "division", "feedback", "mode", "lowCutHz", "highCutHz", "modRateHz", "modDepth", "mix", "outputDb", "bypass"};
}
