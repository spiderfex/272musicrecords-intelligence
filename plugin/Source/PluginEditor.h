#pragma once

#include "PluginProcessor.h"

class VocalFitAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                           private juce::Timer
{
public:
    explicit VocalFitAudioProcessorEditor (VocalFitAudioProcessor&);
    ~VocalFitAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    VocalFitAudioProcessor& audioProcessor;
    juce::Label title;
    juce::Label subtitle;
    juce::Label sidechainStatus;
    juce::Slider spaceSlider, claritySlider, glueSlider, mixSlider;
    juce::Label spaceLabel, clarityLabel, glueLabel, mixLabel;
    juce::TextButton autoFitButton { "AUTO FIT" };
    juce::TextButton bypassButton { "BYPASS" };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SliderAttachment> spaceAttachment, clarityAttachment, glueAttachment, mixAttachment;
    std::unique_ptr<ButtonAttachment> autoFitAttachment, bypassAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalFitAudioProcessorEditor)
};
