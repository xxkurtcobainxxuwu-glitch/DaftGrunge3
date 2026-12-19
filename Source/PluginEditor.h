#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "BinaryData.h" // <--- AJOUTER ICI
#include <memory>
#include <vector>

class DaftLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                           juce::Slider&) override;
    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

class DaftGrungeEditor : public juce::AudioProcessorEditor, private juce::Timer
{
public:
    explicit DaftGrungeEditor (DaftGrungeProcessor&);
    ~DaftGrungeEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    struct LabeledKnob
    {
        juce::Slider slider;
        juce::String label;
        juce::Rectangle<int> bounds;
    };

    void timerCallback() override;
    void addKnob (LabeledKnob& k, const juce::String& paramId, const juce::String& text);

    DaftGrungeProcessor& processor;
    DaftLookAndFeel laf;
    juce::Image bgImage; // <--- AJOUTER ICI

    LabeledKnob satDrive, satLow, satHigh;
    LabeledKnob fuzzDrive, fuzzLow, fuzzHigh;
    LabeledKnob darkLight, crunchDrive, crunchLow, crunchHigh;
    LabeledKnob gate, bitcrush, mix;
    LabeledKnob scopeGain, timebase, masterIn, masterOut;

    LabeledKnob killSpeed, pitchDepth, pitchSpeed, revDuration;
    LabeledKnob tranceRate, tranceDepth, stutterRate, stutterGrid;
    LabeledKnob reduxDecim, reduxCrush, tapeSpeed;
    LabeledKnob scratchRate, scratchDrift, scratchJitter;
    LabeledKnob grainSize, grainDensity, grainScatter;
    LabeledKnob bitSlip, bitOffset;

    juce::ToggleButton screamerBtn { "SCREAMER" };
    juce::ToggleButton holdBtn     { "HOLD" };
    juce::ToggleButton bypassBtn   { "BYPASS" };
    juce::ToggleButton killEngageBtn { "ENGAGE" };
    juce::ToggleButton revTriggerBtn { "TRIGGER" };
    juce::ToggleButton stutterFreezeBtn { "FREEZE" };
    juce::ToggleButton tapeBrakeBtn { "BRAKE" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtt;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> btnAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeEditor)
};
