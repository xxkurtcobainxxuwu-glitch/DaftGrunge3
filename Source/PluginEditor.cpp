#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour kBlueTitle  (0xff7dd3fc);
    const juce::Colour kBlueNeon   (0xff38bdf8);
    const juce::Colour kPinkTrace  (0xfff472b6);
    const juce::Colour kChassisBg  (0xff14171c);
    const juce::Colour kSubBoxBg   (0xff1b1f27);
}

void DaftLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                        float sliderPos, float rotaryStartAngle, float rotaryEndAngle,
                                        juce::Slider&)
{
    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (4.0f);
    const float radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Graduations autour du potard
    for (int t = 0; t <= 10; ++t)
    {
        const float a = rotaryStartAngle + (t / 10.0f) * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const float r1 = radius + 1.5f;
        const float r2 = radius + (t % 5 == 0 ? 5.5f : 3.5f);
        g.setColour (kBlueTitle.withAlpha (t % 5 == 0 ? 0.85f : 0.45f));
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
    ptr.addRoundedRectangle (-1.5f, -rKnob + 3.0f, 3.0f, rKnob * 0.65f, 1.2f);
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

    g.setColour (juce::Colours::black.withAlpha (0.7f));
    g.fillRoundedRectangle (r.translated (1.5f, 2.0f), 4.0f);
    g.setColour (on ? juce::Colour (0xff123248) : juce::Colour (0xff1c2028));
    g.fillRoundedRectangle (r, 4.0f);
    g.setColour (on ? kBlueNeon : juce::Colour (0xff3a424e));
    g.drawRoundedRectangle (r, 4.0f, 1.3f);

    g.setColour (on ? kBlueTitle : kBlueTitle.withAlpha (0.7f));
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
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

void DaftGrungeEditor::addKnob (LabeledKnob& k, const juce::String& paramId, const juce::String& text)
{
    k.label = text;
    k.slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k.slider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
    addAndMakeVisible (k.slider);
    sliderAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (processor.apvts, paramId, k.slider));
}

void DaftGrungeEditor::timerCallback()
{
    repaint();
}

void DaftGrungeEditor::drawScrew (juce::Graphics& g, float cx, float cy)
{
    g.setColour (juce::Colour (0xff2c313a));
    g.fillEllipse (cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);
    g.setColour (juce::Colour (0xff0a0c0e));
    g.drawLine (cx - 3.5f, cy - 1.5f, cx + 3.5f, cy + 1.5f, 1.3f);
}

void DaftGrungeEditor::drawChassisPanel (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title)
{
    // Boîtier en relief sortant de la console
    g.setColour (juce::Colours::black.withAlpha (0.78f));
    g.fillRoundedRectangle (r.toFloat().translated (4.0f, 6.0f), 8.0f);
    g.setColour (kChassisBg);
    g.fillRoundedRectangle (r.toFloat(), 8.0f);
    g.setColour (juce::Colour (0xff3a424d));
    g.drawRoundedRectangle (r.toFloat(), 8.0f, 1.5f);

    g.setColour (kBlueTitle);
    g.setFont (juce::FontOptions (16.5f, juce::Font::bold));
    g.drawText (title, r.getX() + 10, r.getY() + 8, r.getWidth() - 20, 22, juce::Justification::centred);

    drawScrew (g, r.getX() + 12.0f, r.getY() + 16.0f);
    drawScrew (g, r.getRight() - 12.0f, r.getY() + 16.0f);
}

void DaftGrungeEditor::drawSubBox (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title)
{
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.fillRoundedRectangle (r.toFloat().translated (2.0f, 3.0f), 6.0f);
    g.setColour (kSubBoxBg);
    g.fillRoundedRectangle (r.toFloat(), 6.0f);
    g.setColour (juce::Colour (0xff2e3540));
    g.drawRoundedRectangle (r.toFloat(), 6.0f, 1.1f);

    g.setColour (kBlueTitle);
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText (title, r.getX() + 8, r.getY() + 4, r.getWidth() - 16, 16, juce::Justification::centred);
}

void DaftGrungeEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff090b0e));

    // Rayures métal brossé légères
    g.setColour (juce::Colours::white.withAlpha (0.025f));
    for (int y = 0; y < getHeight(); y += 4)
        g.drawHorizontalLine (y, 0.0f, static_cast<float> (getWidth()));

    // Header
    g.setColour (juce::Colour (0xff12151a));
    g.fillRect (0, 0, getWidth(), 62);
    g.setColour (kBlueTitle);
    g.setFont (juce::FontOptions (32.0f, juce::Font::bold));
    g.drawFittedText ("DAFT GRUNGE", 0, 10, getWidth(), 42, juce::Justification::centred, 1);

    // 3 grands boîtiers
    drawChassisPanel (g, { 14, 74, 386, 650 }, "DISTORTION SCULPT");
    drawChassisPanel (g, { 414, 74, 452, 650 }, "VISUALISEUR");
    drawChassisPanel (g, { 880, 74, 386, 650 }, "CUT & GLITCH MODULATION");

    // Sous-boîtiers Gauche
    drawSubBox (g, { 26, 114, 362, 134 }, "SATURATION");
    drawSubBox (g, { 26, 258, 362, 128 }, "FUZZ");
    drawSubBox (g, { 26, 396, 362, 134 }, "CRUNCH");
    drawSubBox (g, { 26, 540, 362, 170 }, "TONE & DYNAMICS");

    // Sous-boîtiers Droite
    drawSubBox (g, { 892, 114, 174, 114 }, "KILLSWITCH");
    drawSubBox (g, { 1078, 114, 176, 114 }, "PITCH MOD");
    drawSubBox (g, { 892, 236, 174, 114 }, "REVERSE");
    drawSubBox (g, { 1078, 236, 176, 114 }, "TRANCE GATE");
    drawSubBox (g, { 892, 358, 174, 118 }, "STUTTER");
    drawSubBox (g, { 1078, 358, 176, 118 }, "SAMPLE REDUX");
    drawSubBox (g, { 892, 484, 174, 114 }, "TAPE STOP");
    drawSubBox (g, { 1078, 484, 176, 114 }, "BUFFER SCRATCH");
    drawSubBox (g, { 892, 606, 174, 106 }, "GRAIN CLOUD");
    drawSubBox (g, { 1078, 606, 176, 106 }, "BIT SLIP");

    // Écran CRT
    g.setColour (kBlueTitle.withAlpha (0.8f));
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText ("SIGNAL MONITOR", 414, 106, 452, 18, juce::Justification::centred);

    juce::Rectangle<float> crt (436, 128, 408, 250);
    g.setColour (juce::Colour (0xff05101a));
    g.fillRoundedRectangle (crt, 14.0f);
    g.setColour (kBlueNeon.withAlpha (0.35f));
    g.drawRoundedRectangle (crt, 14.0f, 3.0f);

    g.setColour (kBlueNeon.withAlpha (0.14f));
    for (int i = 1; i < 6; ++i)
        g.drawHorizontalLine (static_cast<int> (crt.getY() + crt.getHeight() * i / 6.0f), crt.getX() + 8, crt.getRight() - 8);
    for (int i = 1; i < 8; ++i)
        g.drawVerticalLine (static_cast<int> (crt.getX() + crt.getWidth() * i / 8.0f), crt.getY() + 8, crt.getBottom() - 8);

    juce::Path wave;
    const int start = processor.scopeWritePos.load();
    for (int i = 0; i < DaftGrungeProcessor::scopeSize; ++i)
    {
        const float v = processor.scopeData[(start + i) % DaftGrungeProcessor::scopeSize];
        const float px = crt.getX() + 10.0f + (crt.getWidth() - 20.0f) * (i / static_cast<float> (DaftGrungeProcessor::scopeSize - 1));
        const float py = crt.getCentreY() - v * (crt.getHeight() * 0.42f);
        if (i == 0) wave.startNewSubPath (px, py);
        else wave.lineTo (px, py);
    }
    g.setColour (kPinkTrace.withAlpha (0.35f));
    g.strokePath (wave, juce::PathStrokeType (5.0f));
    g.setColour (kPinkTrace);
    g.strokePath (wave, juce::PathStrokeType (1.8f));

    // Barres dB
    auto drawMeter = [&](int y, float level, const juce::String& name) {
        g.setColour (kBlueTitle);
        g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
        g.drawText (name, 438, y, 64, 18, juce::Justification::left);

        juce::Rectangle<float> bar (506, static_cast<float> (y) + 2.0f, 336.0f, 14.0f);
        g.setColour (juce::Colour (0xff0b0e13));
        g.fillRoundedRectangle (bar, 3.0f);

        juce::ColourGradient grad (kBlueNeon, bar.getX(), 0.0f, juce::Colour (0xfff43f5e), bar.getRight(), 0.0f, false);
        grad.addColour (0.62, juce::Colour (0xffa855f7));
        g.setGradientFill (grad);
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * juce::jlimit (0.0f, 1.0f, level)), 3.0f);
    };
    drawMeter (458, processor.inputPeak.load(), "INPUT");
    drawMeter (488, processor.outputPeak.load(), "OUTPUT");

    // Labels de tous les potards en bleu lumineux
    const LabeledKnob* knobs[] = {
        &satDrive, &satLow, &satHigh, &fuzzDrive, &fuzzLow, &fuzzHigh,
        &darkLight, &crunchDrive, &crunchLow, &crunchHigh, &gate, &bitcrush, &mix,
        &scopeGain, &timebase, &masterIn, &masterOut,
        &killSpeed, &pitchDepth, &pitchSpeed, &revDuration,
        &tranceRate, &tranceDepth, &stutterRate, &stutterGrid,
        &reduxDecim, &reduxCrush, &tapeSpeed,
        &scratchRate, &scratchDrift, &scratchJitter,
        &grainSize, &grainDensity, &grainScatter, &bitSlip, &bitOffset
    };
    g.setColour (kBlueTitle);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    for (const auto* k : knobs)
    {
        auto b = k->slider.getBounds();
        g.drawText (k->label, b.getX() - 12, b.getBottom() - 2, b.getWidth() + 24, 15, juce::Justification::centred);
    }
}

void DaftGrungeEditor::resized()
{
    auto place = [](LabeledKnob& k, int x, int y, int w = 64, int h = 64) {
        k.slider.setBounds (x, y, w, h);
    };

    // Gauche
    screamerBtn.setBounds (36, 152, 68, 24);
    place (satDrive, 114, 144);  place (satLow, 206, 144);  place (satHigh, 298, 144);
    place (fuzzDrive, 114, 288); place (fuzzLow, 206, 288); place (fuzzHigh, 298, 288);
    place (darkLight, 38, 428);  place (crunchDrive, 114, 428); place (crunchLow, 206, 428); place (crunchHigh, 298, 428);
    place (gate, 46, 578, 72, 72); place (bitcrush, 136, 578, 72, 72); place (mix, 226, 578, 72, 72);
    holdBtn.setBounds (312, 598, 64, 32);

    // Centre
    place (scopeGain, 444, 388, 56, 56);
    place (timebase, 780, 388, 56, 56);
    place (masterIn, 495, 555, 86, 86);
    place (masterOut, 695, 555, 86, 86);
    bypassBtn.setBounds (1140, 18, 110, 26);

    // Droite
    place (killSpeed, 902, 138, 54, 54);    killEngageBtn.setBounds (970, 152, 82, 26);
    place (pitchDepth, 1094, 138, 54, 54);  place (pitchSpeed, 1180, 138, 54, 54);
    place (revDuration, 902, 260, 54, 54); revTriggerBtn.setBounds (970, 274, 82, 26);
    place (tranceRate, 1094, 260, 54, 54); place (tranceDepth, 1180, 260, 54, 54);
    place (stutterRate, 900, 382, 48, 48); place (stutterGrid, 954, 382, 48, 48); stutterFreezeBtn.setBounds (1006, 392, 54, 26);
    place (reduxDecim, 1094, 382, 54, 54); place (reduxCrush, 1180, 382, 54, 54);
    place (tapeSpeed, 902, 508, 54, 54);   tapeBrakeBtn.setBounds (970, 522, 82, 26);
    place (scratchRate, 1084, 508, 48, 48); place (scratchDrift, 1140, 508, 48, 48); place (scratchJitter, 1196, 508, 48, 48);
    place (grainSize, 898, 628, 46, 46);   place (grainDensity, 952, 628, 46, 46); place (grainScatter, 1006, 628, 46, 46);
    place (bitSlip, 1098, 628, 54, 54);    place (bitOffset, 1184, 628, 54, 54);
}
