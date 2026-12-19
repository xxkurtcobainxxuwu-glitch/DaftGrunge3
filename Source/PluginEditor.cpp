#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour kPinkTrace (0xffff5ec4);
    const juce::Colour kBlueNeon  (0xff38bdf8);
}

void DaftLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider&)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (2.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Dessine l'aiguille lumineuse bleue et le capuchon rotatif
    const float rKnob = radius * 0.72f;
    
    g.setColour (juce::Colours::black.withAlpha (0.4f));
    g.fillEllipse (cx - rKnob + 1.5f, cy - rKnob + 2.5f, rKnob * 2.0f, rKnob * 2.0f);

    juce::ColourGradient grad (juce::Colour (0xff2b323c), cx - rKnob * 0.5f, cy - rKnob * 0.5f,
                               juce::Colour (0xff0a0d12), cx + rKnob * 0.8f, cy + rKnob * 0.8f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - rKnob, cy - rKnob, rKnob * 2.0f, rKnob * 2.0f);

    g.setColour (juce::Colour (0xff485465));
    g.drawEllipse (cx - rKnob, cy - rKnob, rKnob * 2.0f, rKnob * 2.0f, 1.2f);

    // Trait indicateur bleu néon
    juce::Path ptr;
    ptr.addRoundedRectangle (-1.5f, -rKnob + 2.0f, 3.0f, rKnob * 0.7f, 1.2f);
    ptr.applyTransform (juce::AffineTransform::rotation (angle).translated (cx, cy));
    
    g.setColour (kBlueNeon.withAlpha (0.45f));
    g.strokePath (ptr, juce::PathStrokeType (5.0f));
    g.setColour (juce::Colour (0xffe0f2fe));
    g.fillPath (ptr);
}

void DaftLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool, bool)
{
    const bool on = b.getToggleState();
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool isBypass = b.getButtonText().equalsIgnoreCase ("BYPASS");

    g.setColour (juce::Colours::black.withAlpha (0.5f));
    g.fillRoundedRectangle (r.translated (1.0f, 1.5f), 3.0f);

    if (on)
    {
        g.setColour (isBypass ? juce::Colour (0xffef4444) : kBlueNeon);
        g.fillRoundedRectangle (r, 3.0f);
        g.setColour (juce::Colours::white);
    }
    else
    {
        g.setColour (juce::Colour (0xff141921));
        g.fillRoundedRectangle (r, 3.0f);
        g.setColour (juce::Colour (0xff475569));
        g.drawRoundedRectangle (r, 3.0f, 1.2f);
        g.setColour (juce::Colour (0xff94a3b8));
    }

    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawFittedText (b.getButtonText(), b.getLocalBounds(), juce::Justification::centred, 1);
}

DaftGrungeEditor::DaftGrungeEditor (DaftGrungeProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setLookAndFeel (&laf);
    setSize (1280, 740);

    // Charger l'image depuis les ressources embarquées
    bgImage = juce::ImageCache::getFromMemory (BinaryData::background_png, BinaryData::background_pngSize);

    addKnob (satDrive, "satDrive", "DRIVE");
    addKnob (satLow, "satLow", "LOW CUT");
    addKnob (satHigh, "satHigh", "HIGH CUT");

    addKnob (fuzzDrive, "fuzzDrive", "DRIVE");
    addKnob (fuzzLow, "fuzzLow", "LOW CUT");
    addKnob (fuzzHigh, "fuzzHigh", "HIGH CUT");

    addKnob (darkLight, "darkLight", "DARK / LIGHT");
    addKnob (crunchDrive, "crunchDrive", "DRIVE");
    addKnob (crunchLow, "crunchLow", "LOW CUT");
    addKnob (crunchHigh, "crunchHigh", "HIGH CUT");

    addKnob (gate, "gate", "GATE");
    addKnob (bitcrush, "bitcrush", "BITCRUSH");
    addKnob (mix, "mix", "DRY / WET");

    addKnob (scopeGain, "scopeGain", "GAIN");
    addKnob (timebase, "timebase", "TIMEBASE");
    addKnob (masterIn, "inGain", "MASTER INPUT");
    addKnob (masterOut, "outGain", "MASTER OUTPUT");

    addKnob (killSpeed, "killSpeed", "SPEED");
    addKnob (pitchDepth, "pitchDepth", "DEPTH");
    addKnob (pitchSpeed, "pitchSpeed", "SPEED");
    addKnob (revDuration, "revDuration", "DURATION");
    addKnob (tranceRate, "tranceRate", "RATE");
    addKnob (tranceDepth, "tranceDepth", "DEPTH");
    addKnob (stutterRate, "stutterRate", "RATE");
    addKnob (stutterGrid, "stutterGrid", "GRID");
    addKnob (reduxDecim, "reduxDecim", "DECIMATE");
    addKnob (reduxCrush, "reduxCrush", "CRUSH");
    addKnob (tapeSpeed, "tapeSpeed", "SPEED");
    addKnob (scratchRate, "scratchRate", "RATE");
    addKnob (scratchDrift, "scratchDrift", "DRIFT");
    addKnob (scratchJitter, "scratchJitter", "JITTER");
    addKnob (grainSize, "grainSize", "SIZE");
    addKnob (grainDensity, "grainDensity", "DENSITY");
    addKnob (grainScatter, "grainScatter", "SCATTER");
    addKnob (bitSlip, "bitSlip", "SLIP");
    addKnob (bitOffset, "bitOffset", "OFFSET");

    auto attachBtn = [&](juce::ToggleButton& b, const juce::String& id) {
        addAndMakeVisible (b);
        btnAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.apvts, id, b));
    };

    attachBtn (screamerBtn, "screamer");
    attachBtn (holdBtn, "hold");
    attachBtn (bypassBtn, "bypass");
    attachBtn (killEngageBtn, "killEngage");
    attachBtn (revTriggerBtn, "revTrigger");
    attachBtn (stutterFreezeBtn, "stutterFreeze");
    attachBtn (tapeBrakeBtn, "tapeBrake");

    startTimerHz (30);
}

DaftGrungeEditor::~DaftGrungeEditor()
{
    setLookAndFeel (nullptr);
}

void DaftGrungeEditor::addKnob (LabeledKnob& k, const juce::String& paramId, const juce::String&)
{
    k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible (k.slider);
    sliderAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, paramId, k.slider));
}

void DaftGrungeEditor::timerCallback()
{
    repaint();
}

void DaftGrungeEditor::paint (juce::Graphics& g)
{
    // 1. Dessine l'image de fond photoréaliste
    if (bgImage.isValid())
    {
        g.drawImageWithin (bgImage, 0, 0, getWidth(), getHeight(), juce::RectanglePlacement::fillDestination);
    }
    else
    {
        g.fillAll (juce::Colour (0xff0a0d14));
    }

    // 2. Dessine l'onde oscilloscopique rose dynamique dans le CRT
    juce::Rectangle<float> crt (454, 138, 372, 230);
    juce::Graphics::ScopedSaveState state (g);
    g.reduceClipRegion (crt.toNearestInt());

    juce::Path wave;
    const int start = processor.scopeWritePos.load();
    for (int i = 0; i < DaftGrungeProcessor::scopeSize; ++i)
    {
        const float v = processor.scopeData[(start + i) % DaftGrungeProcessor::scopeSize];
        const float px = crt.getX() + 8.0f + (crt.getWidth() - 16.0f) * (i / static_cast<float> (DaftGrungeProcessor::scopeSize - 1));
        const float py = crt.getCentreY() - v * (crt.getHeight() * 0.42f);
        if (i == 0) wave.startNewSubPath (px, py);
        else wave.lineTo (px, py);
    }
    g.setColour (kPinkTrace.withAlpha (0.35f));
    g.strokePath (wave, juce::PathStrokeType (4.5f));
    g.setColour (juce::Colour (0xffffe0f2));
    g.strokePath (wave, juce::PathStrokeType (1.5f));
}

void DaftGrungeEditor::resized()
{
    auto place = [](LabeledKnob& k, int x, int y, int w = 46, int h = 46) {
        k.slider.setBounds (x, y, w, h);
    };

    // Boutons et potards exactement calés sur les positions de la photo :
    screamerBtn.setBounds (50, 150, 48, 22);
    place (satDrive, 116, 140);  place (satLow, 206, 140);  place (satHigh, 296, 140);
    place (fuzzDrive, 116, 282); place (fuzzLow, 206, 282); place (fuzzHigh, 296, 282);
    place (darkLight, 40, 424);  place (crunchDrive, 116, 424); place (crunchLow, 206, 424); place (crunchHigh, 296, 424);
    
    screamerBtn.setBounds (46, 150, 56, 22);
    place (gate, 46, 566, 48, 48);
    place (bitcrush, 114, 566, 54, 54);
    place (mix, 206, 566, 54, 54);
    holdBtn.setBounds (292, 574, 54, 22);

    // Centre
    place (scopeGain, 444, 390, 42, 42);
    place (timebase, 792, 390, 42, 42);
    place (masterIn, 492, 552, 68, 68);
    place (masterOut, 712, 552, 68, 68);
    bypassBtn.setBounds (1134, 18, 92, 22);

    // Droite
    place (killSpeed, 894, 136, 42, 42);    killEngageBtn.setBounds (966, 150, 56, 22);
    place (pitchDepth, 1086, 136, 42, 42);  place (pitchSpeed, 1176, 136, 42, 42);
    place (revDuration, 894, 258, 42, 42); revTriggerBtn.setBounds (966, 272, 56, 22);
    place (tranceRate, 1086, 258, 42, 42); place (tranceDepth, 1176, 258, 42, 42);
    place (stutterRate, 890, 380, 40, 40); place (stutterGrid, 946, 380, 40, 40); stutterFreezeBtn.setBounds (1002, 390, 50, 22);
    place (reduxDecim, 1086, 380, 42, 42); place (reduxCrush, 1176, 380, 42, 42);
    place (tapeSpeed, 894, 504, 42, 42);   tapeBrakeBtn.setBounds (966, 518, 56, 22);
    place (scratchRate, 1076, 504, 38, 38); place (scratchDrift, 1130, 504, 38, 38); place (scratchJitter, 1184, 504, 38, 38);
    place (grainSize, 892, 624, 36, 36);   place (grainDensity, 944, 624, 36, 36); place (grainScatter, 996, 624, 36, 36);
    place (bitSlip, 1088, 624, 42, 42);    place (bitOffset, 1178, 624, 42, 42);
}
