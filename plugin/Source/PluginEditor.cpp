#include "PluginEditor.h"

VocalFitAudioProcessorEditor::VocalFitAudioProcessorEditor (VocalFitAudioProcessor& processor)
    : AudioProcessorEditor (&processor), audioProcessor (processor)
{
    setSize (560, 340);

    title.setText ("272MusicRecords", juce::dontSendNotification);
    title.setFont (juce::Font (22.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (title);

    subtitle.setText ("VOCAL FIT  /  AAX NATIVE", juce::dontSendNotification);
    subtitle.setFont (juce::Font (13.0f));
    subtitle.setColour (juce::Label::textColourId, juce::Colour (0xffaeb8c7));
    addAndMakeVisible (subtitle);

    sidechainStatus.setJustificationType (juce::Justification::centredLeft);
    sidechainStatus.setColour (juce::Label::textColourId, juce::Colour (0xff8fe0b0));
    addAndMakeVisible (sidechainStatus);

    auto setupSlider = [this] (juce::Slider& slider, juce::Label& label, const juce::String& text)
    {
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
        slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xff61d6c5));
        label.setText (text, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setColour (juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible (slider);
        addAndMakeVisible (label);
    };

    setupSlider (spaceSlider, spaceLabel, "SPACE");
    setupSlider (claritySlider, clarityLabel, "CLARITY");
    setupSlider (glueSlider, glueLabel, "GLUE");
    setupSlider (mixSlider, mixLabel, "MIX");

    spaceAttachment = std::make_unique<SliderAttachment> (audioProcessor.parameters, "space", spaceSlider);
    clarityAttachment = std::make_unique<SliderAttachment> (audioProcessor.parameters, "clarity", claritySlider);
    glueAttachment = std::make_unique<SliderAttachment> (audioProcessor.parameters, "glue", glueSlider);
    mixAttachment = std::make_unique<SliderAttachment> (audioProcessor.parameters, "mix", mixSlider);

    autoFitButton.setClickingTogglesState (true);
    bypassButton.setClickingTogglesState (true);
    addAndMakeVisible (autoFitButton);
    addAndMakeVisible (bypassButton);
    autoFitAttachment = std::make_unique<ButtonAttachment> (audioProcessor.parameters, "autoFit", autoFitButton);
    bypassAttachment = std::make_unique<ButtonAttachment> (audioProcessor.parameters, "bypass", bypassButton);

    startTimerHz (8);
}

void VocalFitAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff111722));
    g.setColour (juce::Colour (0xff263344));
    g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (10.0f), 12.0f, 1.0f);
    g.setColour (juce::Colour (0xff61d6c5));
    g.fillRoundedRectangle (14.0f, 76.0f, 532.0f, 2.0f, 1.0f);
    g.setColour (juce::Colour (0xffaeb8c7));
    g.setFont (11.0f);
    g.drawText ("FIRST BUILD: SIDECHAIN ROUTING CHECK", 18, 310, 520, 18, juce::Justification::centred);
}

void VocalFitAudioProcessorEditor::resized()
{
    title.setBounds (20, 14, 260, 30);
    subtitle.setBounds (20, 43, 300, 22);
    sidechainStatus.setBounds (330, 25, 205, 28);

    const int sliderWidth = 112;
    const int startX = 28;
    const int gap = 22;
    juce::Slider* sliders[] = { &spaceSlider, &claritySlider, &glueSlider, &mixSlider };
    juce::Label* labels[] = { &spaceLabel, &clarityLabel, &glueLabel, &mixLabel };
    for (int i = 0; i < 4; ++i)
    {
        const int x = startX + i * (sliderWidth + gap);
        labels[i]->setBounds (x, 102, sliderWidth, 24);
        sliders[i]->setBounds (x, 126, sliderWidth, 142);
    }

    autoFitButton.setBounds (28, 274, 150, 30);
    bypassButton.setBounds (390, 274, 140, 30);
}

void VocalFitAudioProcessorEditor::timerCallback()
{
    const auto level = audioProcessor.getSidechainLevelDb();
    sidechainStatus.setText (level > -90.0f
        ? "BEAT SIDECHAIN  " + juce::String (level, 1) + " dBFS"
        : "BEAT SIDECHAIN  NOT DETECTED", juce::dontSendNotification);
}
