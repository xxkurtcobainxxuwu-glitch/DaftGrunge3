#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour kBlueTitle  (0xff7dd3fc);
    const juce::Colour kBlueNeon   (0xff38bdf8);
    const juce::Colour kPinkTrace  (0xfff472b6);
    const juce::Colour kChassisBg  (0xff14171c);
    const juce::Colour kSubBoxBg   (0xff1b1f27);
    const juce::Colour kVioletMid  (0xffa855f7);
    const juce::Colour kRedBypass  (0xfff43f5e);
}

void DaftLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider&)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (3.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Graduations
    for (int t = 0; t <= 10; ++t)
    {
        const float a = rotaryStartAngle + (t / 10.0f) * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const float r1 = radius + 1.2f;
        const float r2 = radius + (t % 5 == 0 ? 5.0f : 3.0f);
        g.setColour (kBlueTitle.withAlpha (t % 5 == 0 ? 0.75f : 0.35f));
        g.drawLine (cx + std::cos (a) * r1, cy + std::sin (a) * r1, cx + std::cos (a) * r2, cy + std::sin (a) * r2, 1.2f);
    }

    const float rKnob = radius * 0.78f;
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.fillEllipse (cx - rKnob + 2.0f, cy - rKnob + 3.0f, rKnob * 2.0f, rKnob * 2.0f);

    juce::ColourGradient grad (juce::Colour (0xff2e343d), cx - rKnob * 0.5f, cy - rKnob * 0.5f,
                               juce::Colour (0xff0c0e11), cx + rKnob, cy + rKnob, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - rKnob, cy - rKnob, rKnob * 2.0f, rKnob * 2.0f);

    g.setColour (juce::Colour (0xff48515e));
    g.drawEllipse (cx - rKnob, cy - rKnob, rKnob * 2.0f, rKnob * 2.0f, 1.3f);

    juce::Path ptr;
    ptr.addRoundedRectangle (-1.5f, -rKnob + 2.5f, 3.0f, rKnob * 0.65f, 1.2f);
    ptr.applyTransform (juce::AffineTransform::rotation (angle).translated (cx, cy));
    g.setColour (kBlueNeon.withAlpha (0.4f));
    g.strokePath (ptr, juce::PathStrokeType (4.5f));
    g.setColour (kBlueTitle);
    g.fillPath (ptr);
}

void DaftLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool, bool)
{
    const bool on = b.getToggleState();
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool isBypass = b.getButtonText().equalsIgnoreCase ("BYPASS");

    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.fillRoundedRectangle (r.translated (1.2f, 2.0f), 4.0f);
    
    juce::Colour onCol = isBypass ? kRedBypass : kBlueNeon;
    g.setColour (on ? onCol.darker (1.2f) : juce::Colour (0xff1c2028));
    g.fillRoundedRectangle (r, 4.0f);
    g.setColour (on ? onCol : juce::Colour (0xff3a424e));
    g.drawRoundedRectangle (r, 4.0f, 1.3f);

    g.setColour (on ? juce::Colours::white : kBlueTitle.withAlpha (0.7f));
    g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
    g.drawFittedText (b.getButtonText(), b.getLocalBounds(), juce::Justification::centred, 1);
}

DaftGrungeEditor::DaftGrungeEditor (DaftGrungeProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&laf);
    setSize (1280, 740);

    addKnob (satDrive, "satDrive", "DRIVE");
    addKnob (satLow, "satLow", "LOW CUT");
    addKnob (satHigh, "satHigh", "HIGH CUT");

    addKnob (fuzzDrive, "fuzzDrive", "DRIVE");
    addKnob (fuzzLow, "fuzzLow", "LOW CUT");
    addKnob (fuzzHigh, "fuzzHigh", "HIGH CUT");

    addKnob (crunchDrive, "crunchDrive", "DRIVE");
    addKnob (crunchLow, "crunchLow", "LOW CUT");
    addKnob (crunchHigh, "crunchHigh", "HIGH CUT");

    addKnob (bitcDrive, "bitcDrive", "DRIVE");
    addKnob (bitcLow, "bitcLow", "LOW CUT");
    addKnob (bitcHigh, "bitcHigh", "HIGH CUT");

    addKnob (darkLight, "darkLight", "DARK / LIGHT");
    addKnob (dryWet, "mix", "DRY / WET");
    addKnob (punchDrive, "punchDrive", "PUNCH / DRIVE");

    addKnob (scopeGain, "scopeGain", "GAIN");
    addKnob (timebase, "timebase", "TIMEBASE");
    addKnob (masterIn, "inGain", "MASTER INPUT");
    addKnob (masterOut, "outGain", "MASTER OUTPUT");

    addKnob (killSpeed, "killSpeed", "SPEED");
    addKnob (pitchDepth, "
