#include "Engine.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <limits>
#include <vector>

int main() {
  constexpr std::array<double, 3> rates{44100, 48000, 96000};
  constexpr std::array<int, 3> blocks{64, 256, 1024};
  for (double rate : rates) for (int block : blocks) for (int channels = 1; channels <= 2; ++channels) {
    g3x::Engine engine;
    engine.prepare(rate, block, channels);
    std::array<float, g3x::paramCount> params{};
  params[g3x::sync] = 1.000000F;
  params[g3x::division] = 3.000000F;
  params[g3x::feedback] = 0.400000F;
  params[g3x::mode] = 2.000000F;
  params[g3x::lowCutHz] = 20.000000F;
  params[g3x::highCutHz] = 16000.000000F;
  params[g3x::modRateHz] = 0.500000F;
  params[g3x::modDepth] = 0.300000F;
  params[g3x::mix] = 0.350000F;
    engine.setParameters(params);
    std::vector<float> left(static_cast<std::size_t>(block));
    std::vector<float> right(static_cast<std::size_t>(block));
    float* audio[]{left.data(), right.data()};
    const int iterations = std::max(100, static_cast<int>(2.0 * rate / block));
    double seconds = 0.0;
    for (int n = 0; n < iterations; ++n) {
      for (int i = 0; i < block; ++i) {
        float value = 0.4F * std::sin(static_cast<float>(n * block + i) * 0.13F);
        if (n % 13 == 0) value = std::sin(static_cast<float>(n * block + i) * 12.9898F) * 0.8F;
        if (n % 17 == 0) value = 0.0F;
        if (n % 19 == 0) value = 0.5F;
        if (n % 23 == 0 && i == 0) value = 1.0F;
        if (n % 37 == 0) value = 4.0F;
        if (n % 41 == 0) value = -4.0F;
        if (n % 29 == 0 && i == 0) value = std::numeric_limits<float>::quiet_NaN();
        if (n % 31 == 0 && i == 0) value = std::numeric_limits<float>::infinity();
        left[static_cast<std::size_t>(i)] = value;
        right[static_cast<std::size_t>(i)] = -value;
      }
      const auto start = std::chrono::steady_clock::now();
      engine.process(audio, channels, block);
      const auto stop = std::chrono::steady_clock::now();
      seconds += std::chrono::duration<double>(stop - start).count();
      for (int i = 0; i < block; ++i) {
        if (!std::isfinite(left[static_cast<std::size_t>(i)])) return 1;
        if (channels == 2 && !std::isfinite(right[static_cast<std::size_t>(i)])) return 2;
      }
    }
    for (float invalid : {-1000000.0F, 1000000.0F}) {
      params.fill(invalid);
      engine.setParameters(params);
      std::fill(left.begin(), left.end(), 0.1F);
      std::fill(right.begin(), right.end(), -0.1F);
      engine.process(audio, channels, block);
      for (int i = 0; i < block; ++i) {
        if (!std::isfinite(left[static_cast<std::size_t>(i)])) return 3;
        if (channels == 2 && !std::isfinite(right[static_cast<std::size_t>(i)])) return 4;
      }
    }
    const double audioSeconds = static_cast<double>(iterations * block) / rate;
    std::printf("%.0f Hz, %d samples, %d ch: %.2f%% CPU; latency %d samples\n",
      rate, block, channels, 100.0 * seconds / audioSeconds, engine.latencySamples());
  }
}
