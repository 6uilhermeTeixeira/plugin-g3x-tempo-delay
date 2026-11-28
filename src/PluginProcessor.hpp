#pragma once
#include <juce_audio_utils/juce_audio_utils.h>
#include "Engine.hpp"
class PluginProcessor final : public juce::AudioProcessor {
public:
  PluginProcessor();
  void prepareToPlay(double sampleRate, int maxBlockSize) override;
  void releaseResources() override;
  bool isBusesLayoutSupported(const BusesLayout&) const override;
  void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
  juce::AudioProcessorEditor* createEditor() override;
  bool hasEditor() const override { return true; }
  const juce::String getName() const override { return "G3X Tempo Delay"; }
  double getTailLengthSeconds() const override { return 4.0; }
  bool acceptsMidi() const override { return false; }
  bool producesMidi() const override { return false; }
  int getNumPrograms() override { return 1; }
  int getCurrentProgram() override { return 0; }
  void setCurrentProgram(int) override {}
  const juce::String getProgramName(int index) override { return index == 0 ? "Default" : ""; }
  void changeProgramName(int, const juce::String&) override {}
  void getStateInformation(juce::MemoryBlock&) override;
  void setStateInformation(const void*, int) override;
  static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
private:
  g3x::Engine engine_;
  juce::AudioProcessorValueTreeState state_;
};
