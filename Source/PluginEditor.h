#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "BinaryData.h"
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
    void drawChassisPanel (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title);
    void drawSubBox (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title);
    void drawScrew (juce::Graphics& g, float cx, float cy);

    DaftGrungeProcessor& processor;
    DaftLookAndFeel laf;
    juce::Image bgImage;

    // Distortions
    LabeledKnob satDrive, satLow, satHigh;
    LabeledKnob fuzzDrive, fuzzLow, fuzzHigh;
    LabeledKnob crunchDrive, crunchLow, crunchHigh;
    LabeledKnob bitcDrive, bitcLow, bitcHigh;
    LabeledKnob darkLight, dryWet, punchDrive;

    // Visualiseur & Master
    LabeledKnob scopeGain, timebase, masterIn, masterOut;

    // Cut & Glitch Modulation
    LabeledKnob killSpeed;
    LabeledKnob pitchDepth, pitchSpeed, pitchDrift;
    LabeledKnob revDuration;
    LabeledKnob tranceRate, tranceDepth;
    LabeledKnob stutterRate, stutterGrid;
    LabeledKnob reduxDecim, reduxCrush;
    LabeledKnob tapeSpeed;
    LabeledKnob scratchRate, scratchDrift, scratchJitter;
    LabeledKnob wobbleWarp, wobbleFlutter, wobbleWear;
    LabeledKnob echoDelay, echoFeedback, echoColor;

    // Boutons
    juce::ToggleButton modeScreamer { "SCREAMER" };
    juce::ToggleButton modeCandy    { "CANDY" };
    juce::ToggleButton modeDevil    { "DEVIL" };

    juce::ToggleButton bypassBtn        { "BYPASS" };
    juce::ToggleButton killEngageBtn    { "ENGAGE" };
    juce::ToggleButton revTriggerBtn    { "TRIGGER" };
    juce::ToggleButton stutterFreezeBtn { "FREEZE" };
    juce::ToggleButton tapeBrakeBtn     { "BRAKE" };
    juce::ToggleButton echoStyleBtn     { "STYLE" };

    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> sliderAtt;
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment>> btnAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeEditor)
};
