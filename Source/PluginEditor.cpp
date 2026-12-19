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

    bgImage = juce::ImageCache::getFromMemory (BinaryData::background_png, BinaryData::background_pngSize);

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
    addKnob (pitchDepth, "pitchDepth", "DEPTH");
    addKnob (pitchSpeed, "pitchSpeed", "SPEED");
    addKnob (pitchDrift, "pitchDrift", "DRIFT");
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
    addKnob (wobbleWarp, "wobbleWarp", "WARP");
    addKnob (wobbleFlutter, "wobbleFlutter", "FLUTTER");
    addKnob (wobbleWear, "wobbleWear", "WEAR");
    addKnob (echoDelay, "echoDelay", "DELAY");
    addKnob (echoFeedback, "echoFeedback", "FEEDBACK");
    addKnob (echoColor, "echoColor", "COLOR");

    auto attachBtn = [&](juce::ToggleButton& b, const juce::String& id) {
        addAndMakeVisible (b);
        btnAtt.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (processor.apvts, id, b));
    };

    attachBtn (modeScreamer, "screamer");
    attachBtn (modeCandy, "modeCandy");
    attachBtn (modeDevil, "modeDevil");
    attachBtn (bypassBtn, "bypass");
    attachBtn (killEngageBtn, "killEngage");
    attachBtn (revTriggerBtn, "revTrigger");
    attachBtn (stutterFreezeBtn, "stutterFreeze");
    attachBtn (tapeBrakeBtn, "tapeBrake");
    attachBtn (echoStyleBtn, "echoStyle");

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
    g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    g.drawText (title, r.getX() + 8, r.getY() + 4, r.getWidth() - 16, 16, juce::Justification::centred);
}

void DaftGrungeEditor::paint (juce::Graphics& g)
{
    if (bgImage.isValid())
    {
        g.drawImageWithin (bgImage, 0, 0, getWidth(), getHeight(), juce::RectanglePlacement::fillDestination);
    }
    else
    {
        g.fillAll (juce::Colour (0xff090b0e));

        for (int y = 0; y < getHeight(); y += 4)
        {
            g.setColour (juce::Colours::white.withAlpha (0.02f));
            g.drawHorizontalLine (y, 0.0f, static_cast<float> (getWidth()));
        }

        g.setColour (juce::Colour (0xff12151a));
        g.fillRect (0, 0, getWidth(), 62);
        g.setColour (kBlueTitle);
        g.setFont (juce::FontOptions (31.0f, juce::Font::bold));
        g.drawFittedText ("DAFT GRUNGE", 0, 8, getWidth(), 36, juce::Justification::centred, 1);
        g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
        g.drawFittedText ("HYBRID DISTORTION, GLITCH & ANALOG ECHO / VST3 PLUGIN", 0, 42, getWidth(), 14, juce::Justification::centred, 1);

        drawChassisPanel (g, { 14, 74, 386, 650 }, "DISTORTION SCULPT");
        drawChassisPanel (g, { 414, 74, 452, 650 }, "VISUALISEUR");
        drawChassisPanel (g, { 880, 74, 386, 650 }, "CUT & GLITCH MODULATION");

        drawSubBox (g, { 26, 114, 362, 114 }, "SATURATION");
        drawSubBox (g, { 26, 234, 362, 108 }, "FUZZ");
        drawSubBox (g, { 26, 348, 362, 108 }, "CRUNCH");
        drawSubBox (g, { 26, 462, 362, 114 }, "BITCRUSHER (8-BIT GAME BOY)");
        drawSubBox (g, { 26, 582, 362, 128 }, "TONE & DYNAMICS");

        drawSubBox (g, { 892, 114, 174, 114 }, "KILLSWITCH");
        drawSubBox (g, { 1078, 114, 176, 114 }, "PITCH MOD");
        drawSubBox (g, { 892, 234, 174, 114 }, "REVERSE");
        drawSubBox (g, { 1078, 234, 176, 114 }, "TRANCE GATE");
        drawSubBox (g, { 892, 354, 174, 114 }, "STUTTER");
        drawSubBox (g, { 1078, 354, 176, 114 }, "SAMPLE REDUX");
        drawSubBox (g, { 892, 474, 174, 114 }, "TAPE STOP");
        drawSubBox (g, { 1078, 474, 176, 114 }, "BUFFER SCRATCH");
        drawSubBox (g, { 892, 594, 174, 114 }, "CASSETTE WOBBLE");
        drawSubBox (g, { 1078, 594, 176, 114 }, "ECHOBOY DELAY");
    }

    // CRT 1: SIGNAL MONITOR
    juce::Rectangle<float> crt1 (436, 122, 408, 130);
    if (! bgImage.isValid())
    {
        g.setColour (kBlueTitle.withAlpha (0.8f));
        g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText ("SIGNAL MONITOR", 414, 104, 452, 16, juce::Justification::centred);
        g.setColour (juce::Colour (0xff05101a));
        g.fillRoundedRectangle (crt1, 10.0f);
        g.setColour (kBlueNeon.withAlpha (0.35f));
        g.drawRoundedRectangle (crt1, 10.0f, 2.0f);
    }

    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (crt1.toNearestInt());

        juce::Path wave;
        const int start = processor.scopeWritePos.load();
        for (int i = 0; i < DaftGrungeProcessor::scopeSize; ++i)
        {
            const float v = processor.scopeData[(start + i) % DaftGrungeProcessor::scopeSize];
            const float px = crt1.getX() + 10.0f + (crt1.getWidth() - 20.0f) * (i / static_cast<float> (DaftGrungeProcessor::scopeSize - 1));
            const float py = crt1.getCentreY() - v * (crt1.getHeight() * 0.42f);
            if (i == 0) wave.startNewSubPath (px, py);
            else wave.lineTo (px, py);
        }
        g.setColour (kPinkTrace.withAlpha (0.35f));
        g.strokePath (wave, juce::PathStrokeType (4.0f));
        g.setColour (kPinkTrace);
        g.strokePath (wave, juce::PathStrokeType (1.5f));
    }

    // CRT 2: EQ & SPECTRUM VISUALIZER
    juce::Rectangle<float> crt2 (436, 276, 408, 124);
    if (! bgImage.isValid())
    {
        g.setColour (kBlueTitle.withAlpha (0.8f));
        g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
        g.drawText ("EQ & SPECTRUM VISUALIZER", 414, 258, 452, 16, juce::Justification::centred);
        g.setColour (juce::Colour (0xff05101a));
        g.fillRoundedRectangle (crt2, 10.0f);
        g.setColour (kBlueNeon.withAlpha (0.35f));
        g.drawRoundedRectangle (crt2, 10.0f, 2.0f);

        g.setColour (kBlueNeon.withAlpha (0.12f));
        for (float f : { 0.15f, 0.35f, 0.65f, 0.85f })
            g.drawVerticalLine (static_cast<int> (crt2.getX() + crt2.getWidth() * f), crt2.getY(), crt2.getBottom());

        g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
        g.drawText ("20Hz",  static_cast<int> (crt2.getX() + 6), static_cast<int> (crt2.getBottom() - 14), 36, 12, juce::Justification::left);
        g.drawText ("100Hz", static_cast<int> (crt2.getX() + crt2.getWidth() * 0.25f), static_cast<int> (crt2.getBottom() - 14), 36, 12, juce::Justification::centred);
        g.drawText ("1kHz",  static_cast<int> (crt2.getX() + crt2.getWidth() * 0.60f), static_cast<int> (crt2.getBottom() - 14), 36, 12, juce::Justification::centred);
        g.drawText ("10kHz", static_cast<int> (crt2.getRight() - 38), static_cast<int> (crt2.getBottom() - 14), 32, 12, juce::Justification::right);
    }

    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (crt2.toNearestInt());

        const float lowNorm  = juce::jlimit (0.0f, 1.0f, (static_cast<float> (satLow.slider.getValue()) - 20.0f) / 780.0f);
        const float highNorm = juce::jlimit (0.0f, 1.0f, 1.0f - (static_cast<float> (satHigh.slider.getValue()) - 800.0f) / 19200.0f);

        juce::Path eqPath;
        eqPath.startNewSubPath (crt2.getX() + 8.0f, crt2.getCentreY() + lowNorm * 28.0f);
        eqPath.cubicTo (crt2.getX() + crt2.getWidth() * 0.25f, crt2.getCentreY() - 22.0f,
                        crt2.getX() + crt2.getWidth() * 0.65f, crt2.getCentreY() + 14.0f,
                        crt2.getRight() - 8.0f, crt2.getCentreY() - 10.0f + highNorm * 28.0f);
        g.setColour (kBlueNeon.withAlpha (0.8f));
        g.strokePath (eqPath, juce::PathStrokeType (1.8f));
    }

    // Barres dB
    auto drawMeter = [&](int y, float level, const juce::String& name) {
        if (! bgImage.isValid())
        {
            g.setColour (kBlueTitle);
            g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
            g.drawText (name, 438, y, 64, 18, juce::Justification::left);
        }

        juce::Rectangle<float> bar (506, static_cast<float> (y) + 2.0f, 336.0f, 14.0f);
        g.setColour (juce::Colour (0xff0b0e13));
        g.fillRoundedRectangle (bar, 3.0f);

        juce::ColourGradient grad (kBlueNeon, bar.getX(), 0.0f, juce::Colour (0xfff43f5e), bar.getRight(), 0.0f, false);
        grad.addColour (0.62, kVioletMid);
        g.setGradientFill (grad);
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * juce::jlimit (0.0f, 1.0f, level)), 3.0f);
    };
    drawMeter (458, processor.inputPeak.load(),  "INPUT");
    drawMeter (488, processor.outputPeak.load(), "OUTPUT");

    if (! bgImage.isValid())
    {
        const LabeledKnob* knobs[] = {
            &satDrive, &satLow, &satHigh, &fuzzDrive, &fuzzLow, &fuzzHigh,
            &crunchDrive, &crunchLow, &crunchHigh, &bitcDrive, &bitcLow, &bitcHigh,
            &darkLight, &dryWet, &punchDrive, &scopeGain, &timebase, &masterIn, &masterOut,
            &killSpeed, &pitchDepth, &pitchSpeed, &pitchDrift, &revDuration,
            &tranceRate, &tranceDepth, &stutterRate, &stutterGrid,
            &reduxDecim, &reduxCrush, &tapeSpeed,
            &scratchRate, &scratchDrift, &scratchJitter,
            &wobbleWarp, &wobbleFlutter, &wobbleWear,
            &echoDelay, &echoFeedback, &echoColor
        };
        g.setColour (kBlueTitle);
        g.setFont (juce::FontOptions (9.0f, juce::Font::bold));
        for (const auto* k : knobs)
        {
            auto b = k->slider.getBounds();
            g.drawText (k->label, b.getX() - 12, b.getBottom() - 1, b.getWidth() + 24, 14, juce::Justification::centred);
        }
    }
}

void DaftGrungeEditor::resized()
{
    auto place = [](LabeledKnob& k, int x, int y, int w = 54, int h = 54) {
        k.slider.setBounds (x, y, w, h);
    };

    // Colonne Gauche (Distorsions)
    modeScreamer.setBounds (36, 140, 68, 18);
    modeCandy.setBounds    (36, 162, 68, 18);
    modeDevil.setBounds    (36, 184, 68, 18);
    place (satDrive,    114, 140); place (satLow,    206, 140); place (satHigh,    298, 140);
    place (fuzzDrive,   114, 258); place (fuzzLow,   206, 258); place (fuzzHigh,   298, 258);
    place (crunchDrive, 114, 372); place (crunchLow, 206, 372); place (crunchHigh, 298, 372);
    place (bitcDrive,   114, 486); place (bitcLow,   206, 486); place (bitcHigh,   298, 486);

    place (darkLight,   56,  614, 64, 64);
    place (dryWet,      172, 614, 64, 64);
    place (punchDrive,  288, 614, 64, 64);

    // Visualiseur & Masters
    place (scopeGain, 444, 404, 46, 46);
    place (timebase,  788, 404, 46, 46);
    place (masterIn,  495, 555, 82, 82);
    place (masterOut, 695, 555, 82, 82);
    bypassBtn.setBounds (1140, 18, 110, 26);

    // Colonne Droite (Modulation)
    place (killSpeed,     902,  138, 52, 52); killEngageBtn.setBounds (970, 154, 82, 24);
    place (pitchDepth,    1088, 138, 46, 46); place (pitchSpeed,   1142, 138, 46, 46); place (pitchDrift,   1196, 138, 46, 46);
    place (revDuration,   902,  258, 52, 52); revTriggerBtn.setBounds (970, 274, 82, 24);
    place (tranceRate,    1094, 258, 52, 52); place (tranceDepth,  1180, 258, 52, 52);
    place (stutterRate,   900,  378, 46, 46); place (stutterGrid,  954,  378, 46, 46); stutterFreezeBtn.setBounds (1006, 388, 54, 24);
    place (reduxDecim,    1094, 378, 52, 52); place (reduxCrush,   1180, 378, 52, 52);
    place (tapeSpeed,     902,  498, 52, 52); tapeBrakeBtn.setBounds (970, 514, 82, 24);
    place (scratchRate,   1084, 498, 46, 46); place (scratchDrift, 1140, 498, 46, 46); place (scratchJitter,  1196, 498, 46, 46);
    place (wobbleWarp,    900,  618, 46, 46); place (wobbleFlutter,954,  618, 46, 46); place (wobbleWear,     1008, 618, 46, 46);
    place (echoDelay,     1084, 618, 42, 42); place (echoFeedback, 1134, 618, 42, 42); place (echoColor,      1184, 618, 42, 42);
    echoStyleBtn.setBounds (1232, 628, 18, 18);
}
