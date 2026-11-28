#pragma once

#include <juce_audio_utils/juce_audio_utils.h>
#include <memory>
#include <vector>

class PluginEditor final : public juce::AudioProcessorEditor {
public:
  PluginEditor(juce::AudioProcessor&, juce::AudioProcessorValueTreeState&,
               juce::String productName, juce::String subtitle);
  ~PluginEditor() override;
  void paint(juce::Graphics&) override;
  void resized() override;

private:
  class ParameterRow;
  juce::AudioProcessor& processor_;
  juce::AudioProcessorValueTreeState& state_;
  juce::ComboBox presets_;
  juce::Label title_;
  juce::Label subtitle_;
  juce::Label footer_;
  juce::Component content_;
  juce::Viewport viewport_;
  std::vector<std::unique_ptr<ParameterRow>> rows_;
};
