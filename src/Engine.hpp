#pragma once
#include <array>
#include <cstddef>
#include <vector>
#include "ParameterIds.hpp"
namespace g3x {
class Engine {
public:
  void prepare(double sampleRate, int maxBlockSize, int channels);
  void reset() noexcept;
  void setParameters(const std::array<float, paramCount>& values) noexcept { params_ = values; }
  void setTempo(double bpm) noexcept;
  void process(float* const* channels, int channelCount, int sampleCount) noexcept;
  int latencySamples() const noexcept { return 0; }
private:
  float read(int channel, double delaySamples) const noexcept;
  double rate_{48000.0}, bpm_{120.0}, phase_{};
  std::array<float, paramCount> params_{};
  std::array<std::vector<float>, 2> ring_;
  std::array<float, 2> lowPass_{}, lowCut_{};
  std::size_t cursor_{};
  double oldDelay_{18000.0}, newDelay_{18000.0};
  int fadeRemaining_{}, fadeLength_{960};
};
}
