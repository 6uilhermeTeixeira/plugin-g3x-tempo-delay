#include "PluginEditor.hpp"

#include "ParameterIds.hpp"

namespace {
const juce::Colour background{0xff10171d};
const juce::Colour panel{0xff19232b};
const juce::Colour text{0xffedf3f5};
const juce::Colour muted{0xff9cabb4};
const juce::Colour accent{0xff4bd6bd};
}

class PluginEditor::ParameterRow final : public juce::Component {
public:
  ParameterRow(juce::AudioProcessorValueTreeState& state, juce::String id)
    : state_(state), id_(std::move(id)) {
    auto* parameter = state_.getParameter(id_);
    label_.setText(parameter != nullptr ? parameter->getName(64) : id_,
                   juce::dontSendNotification);
    label_.setColour(juce::Label::textColourId, text);
    label_.setFont(juce::FontOptions{14.0f});
    label_.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(label_);

    if (parameter == nullptr)
      return;
    const auto accessibleName = parameter->getName(64);

    if (parameter->isBoolean()) {
      toggle_.setButtonText("On");
      toggle_.setName(accessibleName);
      toggle_.setTooltip(accessibleName);
      toggle_.setWantsKeyboardFocus(true);
      toggle_.setColour(juce::ToggleButton::textColourId, text);
      addAndMakeVisible(toggle_);
      buttonAttachment_ = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(
        state_, id_, toggle_);
    } else {
      const auto values = parameter->getAllValueStrings();
      if (parameter->isDiscrete() && values.size() > 1) {
        combo_.setName(accessibleName);
        combo_.setTooltip(accessibleName);
        combo_.setWantsKeyboardFocus(true);
        for (int i = 0; i < values.size(); ++i)
          combo_.addItem(values[i], i + 1);
        combo_.setColour(juce::ComboBox::backgroundColourId, background);
        combo_.setColour(juce::ComboBox::textColourId, text);
        combo_.setColour(juce::ComboBox::outlineColourId, accent.withAlpha(0.35f));
        addAndMakeVisible(combo_);
        comboAttachment_ =
          std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            state_, id_, combo_);
      } else {
        slider_.setName(accessibleName);
        slider_.setTooltip(accessibleName);
        slider_.setWantsKeyboardFocus(true);
        slider_.setSliderStyle(juce::Slider::LinearHorizontal);
        slider_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 90, 26);
        slider_.setColour(juce::Slider::trackColourId, accent);
        slider_.setColour(juce::Slider::thumbColourId, text);
        slider_.setColour(juce::Slider::textBoxTextColourId, text);
        slider_.setColour(juce::Slider::textBoxBackgroundColourId, background);
        slider_.setColour(juce::Slider::textBoxOutlineColourId, accent.withAlpha(0.35f));
        slider_.setNumDecimalPlacesToDisplay(2);
        addAndMakeVisible(slider_);
        sliderAttachment_ =
          std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            state_, id_, slider_);
      }
    }
  }

  void paint(juce::Graphics& g) override {
    auto area = getLocalBounds().toFloat();
    g.setColour(panel);
    g.fillRoundedRectangle(area, 9.0f);
    g.setColour(accent.withAlpha(0.75f));
    g.fillRoundedRectangle(area.removeFromLeft(3.0f), 1.5f);
  }

  void resized() override {
    auto area = getLocalBounds().reduced(14, 7);
    label_.setBounds(area.removeFromTop(23));
    area.removeFromTop(3);
    if (sliderAttachment_ != nullptr)
      slider_.setBounds(area);
    else if (comboAttachment_ != nullptr)
      combo_.setBounds(area.removeFromTop(30));
    else if (buttonAttachment_ != nullptr)
      toggle_.setBounds(area.removeFromTop(30));
  }

private:
  juce::AudioProcessorValueTreeState& state_;
  juce::String id_;
  juce::Label label_;
  juce::Slider slider_;
  juce::ComboBox combo_;
  juce::ToggleButton toggle_;
  std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> sliderAttachment_;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> comboAttachment_;
  std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> buttonAttachment_;
};

PluginEditor::PluginEditor(juce::AudioProcessor& processor,
                           juce::AudioProcessorValueTreeState& state,
                           juce::String productName, juce::String subtitle)
  : AudioProcessorEditor(processor), processor_(processor), state_(state) {
  setResizable(true, true);
  setResizeLimits(620, 460, 1160, 900);
  setSize(900, 680);

  title_.setText(std::move(productName), juce::dontSendNotification);
  title_.setFont(juce::FontOptions{25.0f}.withStyle("Bold"));
  title_.setColour(juce::Label::textColourId, text);
  addAndMakeVisible(title_);

  subtitle_.setText(std::move(subtitle), juce::dontSendNotification);
  subtitle_.setFont(juce::FontOptions{13.0f});
  subtitle_.setColour(juce::Label::textColourId, muted);
  addAndMakeVisible(subtitle_);

  for (int i = 0; i < processor_.getNumPrograms(); ++i)
    presets_.addItem(processor_.getProgramName(i), i + 1);
  presets_.setName("Factory preset");
  presets_.setTooltip("Choose a factory preset");
  presets_.setWantsKeyboardFocus(true);
  presets_.setSelectedId(processor_.getCurrentProgram() + 1, juce::dontSendNotification);
  presets_.onChange = [this] { processor_.setCurrentProgram(presets_.getSelectedId() - 1); };
  presets_.setColour(juce::ComboBox::backgroundColourId, background);
  presets_.setColour(juce::ComboBox::textColourId, text);
  addAndMakeVisible(presets_);

  footer_.setText("G3X AUDIO   |   REAL-TIME PROCESSING   |   VST3", juce::dontSendNotification);
  footer_.setFont(juce::FontOptions{10.0f}.withStyle("Bold"));
  footer_.setColour(juce::Label::textColourId, accent);
  addAndMakeVisible(footer_);

  for (const auto* id : g3x::paramIds) {
    auto row = std::make_unique<ParameterRow>(state_, id);
    content_.addAndMakeVisible(*row);
    rows_.push_back(std::move(row));
  }
  viewport_.setViewedComponent(&content_, false);
  viewport_.setScrollBarsShown(true, false);
  viewport_.setColour(juce::ScrollBar::thumbColourId, accent.withAlpha(0.7f));
  addAndMakeVisible(viewport_);
  resized();
}

PluginEditor::~PluginEditor() = default;

void PluginEditor::paint(juce::Graphics& g) {
  g.fillAll(background);
  g.setColour(accent);
  g.fillRect(0, 0, getWidth(), 4);
}

void PluginEditor::resized() {
  auto area = getLocalBounds().reduced(26, 20);
  area.removeFromTop(4);
  title_.setBounds(area.removeFromTop(38));
  subtitle_.setBounds(area.removeFromTop(25));
  presets_.setBounds(area.removeFromTop(30).removeFromRight(220));
  area.removeFromTop(10);
  footer_.setBounds(area.removeFromBottom(22));
  area.removeFromBottom(8);

  const int columns = getWidth() >= 800 ? 2 : 1;
  const int columnWidth = (area.getWidth() - (columns - 1) * 14) / columns;
  const int rowsPerColumn = (static_cast<int>(rows_.size()) + columns - 1) / columns;
  const int rowHeight = 76;
  content_.setSize(area.getWidth(), std::max(area.getHeight(), rowsPerColumn * (rowHeight + 9)));
  for (std::size_t i = 0; i < rows_.size(); ++i) {
    const auto column = static_cast<int>(i / static_cast<std::size_t>(rowsPerColumn));
    const auto row = static_cast<int>(i % static_cast<std::size_t>(rowsPerColumn));
    rows_[i]->setBounds(column * (columnWidth + 14), row * (rowHeight + 9),
                        columnWidth, rowHeight);
  }
  viewport_.setBounds(area);
}
