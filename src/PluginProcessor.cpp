#include "PluginProcessor.hpp"
#include "PluginEditor.hpp"
#include <array>
#include <atomic>
#include <memory>
#include "ParameterIds.hpp"

PluginProcessor::PluginProcessor()
  : AudioProcessor(BusesProperties().withInput("Input", juce::AudioChannelSet::stereo(), true)
                                  .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
    state_(*this, nullptr, "state", createLayout()) {}

juce::AudioProcessorValueTreeState::ParameterLayout PluginProcessor::createLayout() {
  juce::AudioProcessorValueTreeState::ParameterLayout layout;
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"timeMs", 1}, "Time", juce::NormalisableRange<float>{1.000000F, 2000.000000F}, 375.000000F));
  layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"sync", 1}, "Sync", true));
  layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"division", 1}, "Division", juce::StringArray{"1/32", "1/16", "1/8", "1/4", "1/2", "1/1"}, 3));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"feedback", 1}, "Feedback", juce::NormalisableRange<float>{0.000000F, 0.950000F}, 0.350000F));
  layout.add(std::make_unique<juce::AudioParameterChoice>(juce::ParameterID{"mode", 1}, "Mode", juce::StringArray{"Mono", "Dual", "Ping-Pong"}, 0));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"lowCutHz", 1}, "Low cut", juce::NormalisableRange<float>{20.000000F, 2000.000000F}, 20.000000F));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"highCutHz", 1}, "High cut", juce::NormalisableRange<float>{1000.000000F, 20000.000000F}, 16000.000000F));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"modRateHz", 1}, "Mod rate", juce::NormalisableRange<float>{0.050000F, 8.000000F}, 0.500000F));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"modDepth", 1}, "Mod depth", juce::NormalisableRange<float>{0.000000F, 1.000000F}, 0.000000F));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"mix", 1}, "Mix", juce::NormalisableRange<float>{0.000000F, 1.000000F}, 0.350000F));
  layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"outputDb", 1}, "Output", juce::NormalisableRange<float>{-24.000000F, 12.000000F}, 0.000000F));
  layout.add(std::make_unique<juce::AudioParameterBool>(juce::ParameterID{"bypass", 1}, "Bypass", false));
  return layout;
}
void PluginProcessor::prepareToPlay(double rate, int maxBlockSize) {
  engine_.prepare(rate, maxBlockSize, getTotalNumOutputChannels());
  setLatencySamples(engine_.latencySamples());
}
void PluginProcessor::releaseResources() { engine_.reset(); }
bool PluginProcessor::isBusesLayoutSupported(const BusesLayout& layout) const {
  const auto in = layout.getMainInputChannelSet();
  return in == layout.getMainOutputChannelSet() &&
    (in == juce::AudioChannelSet::mono() || in == juce::AudioChannelSet::stereo());
}
void PluginProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
  juce::ScopedNoDenormals noDenormals;
  if (auto* playhead = getPlayHead())
    if (auto position = playhead->getPosition())
      if (auto bpm = position->getBpm()) engine_.setTempo(*bpm);
  std::array<float, g3x::paramCount> values{};
  for (std::size_t i=0; i<values.size(); ++i)
    values[i] = state_.getRawParameterValue(g3x::paramIds[i])->load();
  engine_.setParameters(values);
  std::array<float*, 2> channels{};
  for (int i=0; i<juce::jmin(2, buffer.getNumChannels()); ++i)
    channels[static_cast<std::size_t>(i)] = buffer.getWritePointer(i);
  engine_.process(channels.data(), juce::jmin(2, buffer.getNumChannels()), buffer.getNumSamples());
}
juce::AudioProcessorEditor* PluginProcessor::createEditor() {
  return new PluginEditor(*this, state_, getName(), "Tempo-synced echoes | feedback, tone and stereo movement");
}
const juce::String PluginProcessor::getProgramName(int index) {
  static constexpr const char* names[] = {"Default", "Slap", "Ping Pong"};
  return index >= 0 && index < 3 ? names[index] : juce::String{};
}
void PluginProcessor::setCurrentProgram(int index) {
  if (index < 0 || index >= 3) return;
  for (const auto* id : g3x::paramIds)
    if (auto* parameter = state_.getParameter(id))
      parameter->setValueNotifyingHost(parameter->getDefaultValue());
  if (index == 1) {
    if (auto* parameter = state_.getParameter("sync"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(0.000000f));
    if (auto* parameter = state_.getParameter("timeMs"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(110.000000f));
    if (auto* parameter = state_.getParameter("feedback"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(0.160000f));
    if (auto* parameter = state_.getParameter("mix"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(0.240000f));
  }
  if (index == 2) {
    if (auto* parameter = state_.getParameter("mode"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(2.000000f));
    if (auto* parameter = state_.getParameter("feedback"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(0.480000f));
    if (auto* parameter = state_.getParameter("mix"))
      parameter->setValueNotifyingHost(parameter->convertTo0to1(0.400000f));
  }
  currentProgram_.store(index);
}
void PluginProcessor::getStateInformation(juce::MemoryBlock& dest) {
  auto snapshot = state_.copyState();
  snapshot.setProperty("stateVersion", 1, nullptr);
  snapshot.setProperty("factoryProgram", currentProgram_.load(), nullptr);
  if (auto xml = snapshot.createXml()) copyXmlToBinary(*xml, dest);
}
void PluginProcessor::setStateInformation(const void* data, int size) {
  if (auto xml = getXmlFromBinary(data, size)) {
    auto tree = juce::ValueTree::fromXml(*xml);
    if (tree.hasType(state_.state.getType())) {
      currentProgram_.store(juce::jlimit(0, 2, static_cast<int>(tree.getProperty("factoryProgram", 0))));
      state_.replaceState(tree);
    }
  }
}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new PluginProcessor(); }
