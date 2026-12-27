#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
juce::AudioProcessorValueTreeState::ParameterLayout makeParameters()
{
    using Float = juce::AudioParameterFloat;
    using Bool = juce::AudioParameterBool;
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<Bool> ("autoFit", "AUTO FIT", false));
    layout.add (std::make_unique<Float> ("space", "SPACE",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 35.0f));
    layout.add (std::make_unique<Float> ("clarity", "CLARITY",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 20.0f));
    layout.add (std::make_unique<Float> ("glue", "GLUE",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 15.0f));
    layout.add (std::make_unique<Float> ("mix", "MIX",
        juce::NormalisableRange<float> (0.0f, 100.0f, 0.1f), 100.0f));
    layout.add (std::make_unique<Bool> ("bypass", "BYPASS", false));
    return layout;
}
}

VocalFitAudioProcessor::VocalFitAudioProcessor()
    : AudioProcessor (BusesProperties()
          .withInput ("Vocal", juce::AudioChannelSet::stereo(), true)
          .withInput ("Beat Sidechain", juce::AudioChannelSet::stereo(), false)
          .withOutput ("Vocal Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "VOCAL_FIT_STATE", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout VocalFitAudioProcessor::createParameterLayout()
{
    return makeParameters();
}

void VocalFitAudioProcessor::prepareToPlay (double, int)
{
    sidechainLevelDb.store (-100.0f, std::memory_order_relaxed);
}

void VocalFitAudioProcessor::releaseResources()
{
}

bool VocalFitAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    const auto mainIn = layouts.getMainInputChannelSet();
    const auto mainOut = layouts.getMainOutputChannelSet();
    if (mainIn != juce::AudioChannelSet::mono() && mainIn != juce::AudioChannelSet::stereo())
        return false;
    if (mainOut != mainIn)
        return false;

    const auto sidechain = layouts.getChannelSet (true, 1);
    return sidechain.isDisabled()
        || sidechain == juce::AudioChannelSet::mono()
        || sidechain == juce::AudioChannelSet::stereo();
}

void VocalFitAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer,
                                           juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // First milestone: transparent pass-through plus sidechain metering.
    // Spectral analysis and gain processing will be added only after the
    // auxiliary bus has been validated in Pro Tools AAX.
    auto sidechain = getBusBuffer (buffer, true, 1);
    if (sidechain.getNumChannels() == 0 || sidechain.getNumSamples() == 0)
    {
        sidechainLevelDb.store (-100.0f, std::memory_order_relaxed);
        return;
    }

    double sumSquares = 0.0;
    const auto samples = sidechain.getNumSamples();
    for (int channel = 0; channel < sidechain.getNumChannels(); ++channel)
    {
        const auto* data = sidechain.getReadPointer (channel);
        for (int sample = 0; sample < samples; ++sample)
            sumSquares += static_cast<double> (data[sample]) * data[sample];
    }

    const auto count = juce::jmax (1, samples * sidechain.getNumChannels());
    const auto rms = std::sqrt (sumSquares / static_cast<double> (count));
    const auto db = rms > 0.0 ? juce::Decibels::gainToDecibels (static_cast<float> (rms)) : -100.0f;
    sidechainLevelDb.store (db, std::memory_order_relaxed);
}

juce::AudioProcessorEditor* VocalFitAudioProcessor::createEditor()
{
    return new VocalFitAudioProcessorEditor (*this);
}

void VocalFitAudioProcessor::getStateInformation (juce::MemoryBlock& destinationData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destinationData);
}

void VocalFitAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new VocalFitAudioProcessor();
}
