#include "Engine.hpp"
#include <algorithm>
#include <array>
#include <cmath>
namespace g3x {
namespace {
constexpr double pi = 3.14159265358979323846;
float clean(float value) noexcept { return std::isfinite(value) ? value : 0.0F; }
}
void Engine::prepare(double sampleRate, int, int) {
  rate_ = std::isfinite(sampleRate) ? std::clamp(sampleRate, 8000.0, 192000.0) : 48000.0;
  const auto size = static_cast<std::size_t>(rate_ * 2.1) + 4;
  for (auto& channel : ring_) channel.assign(size, 0.0F);
  fadeLength_ = std::max(1, static_cast<int>(rate_ * 0.02));
  oldDelay_ = newDelay_ = rate_ * 0.375;
  reset();
}
void Engine::reset() noexcept {
  for (auto& channel : ring_) std::fill(channel.begin(), channel.end(), 0.0F);
  lowPass_.fill(0.0F); lowCut_.fill(0.0F);
  cursor_ = 0; phase_ = 0.0; fadeRemaining_ = 0;
}
void Engine::setTempo(double bpm) noexcept {
  if (std::isfinite(bpm) && bpm >= 20.0 && bpm <= 400.0) bpm_ = bpm;
}
float Engine::read(int channel, double delaySamples) const noexcept {
  const auto& line = ring_[static_cast<std::size_t>(channel)];
  if (line.empty()) return 0.0F;
  const auto length = static_cast<double>(line.size());
  double pos = static_cast<double>(cursor_) - std::clamp(delaySamples, 1.0, length - 2.0);
  if (pos < 0.0) pos += length;
  const auto a = static_cast<std::size_t>(pos);
  const auto b = (a + 1) % line.size();
  const auto t = static_cast<float>(pos - static_cast<double>(a));
  return line[a] + (line[b] - line[a]) * t;
}
void Engine::process(float* const* channels, int channelCount, int sampleCount) noexcept {
  if (!channels || ring_[0].empty() || sampleCount <= 0) return;
  channelCount = std::clamp(channelCount, 0, 2);
  const std::array<double, 6> beats{0.125, 0.25, 0.5, 1.0, 2.0, 4.0};
  const int division = std::clamp(static_cast<int>(params_[g3x::division]), 0, 5);
  const double seconds = params_[sync] > 0.5F ? 60.0 / bpm_ * beats[division]
    : static_cast<double>(params_[timeMs]) / 1000.0;
  const double target = std::clamp(seconds * rate_, 1.0,
    static_cast<double>(ring_[0].size() - 2));
  if (std::abs(target - newDelay_) > 0.5) {
    oldDelay_ = newDelay_; newDelay_ = target; fadeRemaining_ = fadeLength_;
  }
  const auto modeValue = std::clamp(static_cast<int>(params_[mode]), 0, 2);
  const auto feedbackGain = std::clamp(params_[feedback], 0.0F, 0.95F);
  const auto mixValue = std::clamp(params_[mix], 0.0F, 1.0F);
  const auto gain = std::pow(10.0F, params_[outputDb] / 20.0F);
  const auto rateHz = std::clamp(params_[modRateHz], 0.05F, 8.0F);
  const auto depth = std::clamp(params_[modDepth], 0.0F, 1.0F);
  const auto lowHz = std::clamp(params_[lowCutHz], 20.0F, 2000.0F);
  const auto highHz = std::clamp(params_[highCutHz], 1000.0F,
    static_cast<float>(rate_ * 0.45));
  const auto lowCoeff = static_cast<float>(1.0 - std::exp(-2.0 * pi * lowHz / rate_));
  const auto highCoeff = static_cast<float>(1.0 - std::exp(-2.0 * pi * highHz / rate_));
  for (int sample = 0; sample < sampleCount; ++sample) {
    std::array<float, 2> dry{}, wet{};
    for (int ch = 0; ch < channelCount; ++ch) {
      if (!channels[ch]) continue;
      dry[ch] = clean(channels[ch][sample]);
      const double channelRatio = modeValue == 1 && ch == 1 ? 0.75 : 1.0;
      const double mod = std::sin(phase_ + (ch == 1 ? pi * 0.5 : 0.0))
        * depth * std::min(rate_ * 0.008, newDelay_ * 0.1);
      const float newest = read(ch, newDelay_ * channelRatio + mod);
      if (fadeRemaining_ > 0) {
        const auto t = 1.0F - static_cast<float>(fadeRemaining_) / fadeLength_;
        wet[ch] = read(ch, oldDelay_ * channelRatio + mod) * (1.0F - t) + newest * t;
      } else wet[ch] = newest;
    }
    for (int ch = 0; ch < channelCount; ++ch) {
      if (!channels[ch]) continue;
      const auto source = modeValue == 2 && channelCount == 2 ? wet[1-ch] : wet[ch];
      lowPass_[ch] += highCoeff * (source - lowPass_[ch]);
      lowCut_[ch] += lowCoeff * (lowPass_[ch] - lowCut_[ch]);
      const float filtered = lowPass_[ch] - lowCut_[ch];
      ring_[ch][cursor_] = clean(dry[ch] + filtered * feedbackGain);
      const auto out = params_[bypass] > 0.5F ? dry[ch]
        : (dry[ch] * (1.0F - mixValue) + wet[ch] * mixValue) * gain;
      channels[ch][sample] = clean(out);
    }
    if (fadeRemaining_ > 0) --fadeRemaining_;
    phase_ += 2.0 * pi * rateHz / rate_;
    if (phase_ >= 2.0 * pi) phase_ -= 2.0 * pi;
    cursor_ = (cursor_ + 1) % ring_[0].size();
  }
}
}
