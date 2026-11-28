#include "Engine.hpp"
#include <array>
#include <cmath>
#include <vector>
int main() {
  g3x::Engine engine;
  engine.prepare(48000.0, 512, 1);
  std::array<float, g3x::paramCount> p{};
  p[g3x::timeMs]=100.0F; p[g3x::highCutHz]=16000.0F;
  p[g3x::lowCutHz]=20.0F; p[g3x::mix]=1.0F;
  engine.setParameters(p);
  std::vector<float> audio(6000,0.0F); audio[0]=1.0F;
  float* channels[]{audio.data()};
  engine.process(channels,1,static_cast<int>(audio.size()));
  if (std::abs(audio[4800]) < 0.5F || std::abs(audio[0]) > 0.001F) return 1;
  for (const auto x: audio) if (!std::isfinite(x)) return 2;
  engine.reset();
  p[g3x::bypass]=1.0F; engine.setParameters(p);
  audio.assign(128,0.0F); audio[0]=0.5F; channels[0]=audio.data();
  engine.process(channels,1,128);
  return audio[0] == 0.5F ? 0 : 3;
}
