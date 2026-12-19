#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour kBlueTitle  (0xff7dd3fc);
    const juce::Colour kBlueNeon   (0xff38bdf8);
    const juce::Colour kPinkTrace  (0xffff5ec4);
    const juce::Colour kVioletMid  (0xffa855f7);
    const juce::Colour kRedBypass  (0xfff43f5e);

    uint32_t fastRand (uint32_t& s)
    {
        s = s * 1664525u + 1013904223u;
        return s;
    }

    void drawGlowText (juce::Graphics& g, const juce::String& text, juce::Rectangle<float> area,
                       float fontSize, juce::Colour core, juce::Colour glow,
                       juce::Justification just = juce::Justification::centred)
    {
        juce::Font f (juce::FontOptions (fontSize, juce::Font::bold));
        g.setFont (f);

        // Halo diffus multi-couches
        g.setColour (glow.withAlpha (0.14f));
        for (float dx : { -3.0f, 0.0f, 3.0f })
            for (float dy : { -2.0f, 0.0f, 2.0f })
                g.drawFittedText (text, area.translated (dx, dy).toNearestInt(), just, 1);

        g.setColour (glow.withAlpha (0.32f));
        g.drawFittedText (text, area.translated (0.0f, -1.0f).toNearestInt(), just, 1);
        g.drawFittedText (text, area.translated (0.0f, 1.0f).toNearestInt(), just, 1);

        g.setColour (core);
        g.drawFittedText (text, area.toNearestInt(), just, 1);
    }

    juce::Image createBrushedMetalTexture (int w, int h, uint32_t seed, float baseDark, float contrast)
    {
        juce::Image img (juce::Image::ARGB, w, h, true);
        juce::Image::BitmapData data (img, juce::Image::BitmapData::writeOnly);

        uint32_t state = seed;
        std::vector<float> rowBias (static_cast<size_t> (h), 0.0f);
        for (int y = 0; y < h; ++y)
            rowBias[static_cast<size_t> (y)] = ((fastRand (state) & 0xffu) / 255.0f - 0.5f) * contrast;

        for (int y = 0; y < h; ++y)
        {
            float streak = 0.0f;
            for (int x = 0; x < w; ++x)
            {
                const float n = ((fastRand (state) & 0xffu) / 255.0f - 0.5f);
                streak = streak * 0.86f + n * 0.14f;
                const float microScratch = ((fastRand (state) & 0x3ffu) == 0u) ? 0.18f : 0.0f;
                const float v = juce::jlimit (0.0f, 1.0f, baseDark + rowBias[static_cast<size_t> (y)] * 0.55f + streak * contrast + microScratch);

                const auto c = static_cast<uint8_t> (v * 255.0f);
                auto* px = reinterpret_cast<uint32_t*> (data.getLinePointer (y) + x * data.pixelStride);
                *px = (0xffu << 24)
                    | (static_cast<uint32_t> (juce::jmin (255, c + 4)) << 16)
                    | (static_cast<uint32_t> (juce::jmin (255, c + 8)) << 8)
                    | static_cast<uint32_t> (juce::jmin (255, c + 15));
            }
        }
        return img;
    }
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

    // Graduations + halo bleu discret
    for (int t = 0; t <= 10; ++t)
    {
        const float a = rotaryStartAngle + (t / 10.0f) * (rotaryEndAngle - rotaryStartAngle) - juce::MathConstants<float>::halfPi;
        const float r1 = radius + 1.0f;
        const float r2 = radius + (t % 5 == 0 ? 5.2f : 3.0f);
        const bool lit = (t / 10.0f) <= sliderPos;
        g.setColour (lit ? kBlueNeon.withAlpha (0.9f) : kBlueTitle.withAlpha (0.35f));
        g.drawLine (cx + std::cos (a) * r1, cy + std::sin (a) * r1,
                    cx + std::cos (a) * r2, cy + std::sin (a) * r2, t % 5 == 0 ? 1.6f : 1.0f);
    }

    // Collerette / ombre portée hardware
    const float rKnob = radius * 0.78f;
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillEllipse (cx - rKnob + 2.5f, cy - rKnob + 4.0f, rKnob * 2.0f, rKnob * 2.0f);

    g.setColour (juce::Colour (0xff05070a));
    g.drawEllipse (cx - rKnob - 1.5f, cy - rKnob - 1.5f, (rKnob + 1.5f) * 2.0f, (rKnob + 1.5f) * 2.0f, 2.0f);

    // Corps satiné avec reflet supérieur
    juce::ColourGradient grad (juce::Colour (0xff3a414c), cx - rKnob * 0.45f, cy - rKnob * 0.65f,
                               juce::Colour (0xff090b0e), cx + rKnob * 0.7f, cy + rKnob * 0.8f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - rKnob, cy - rKnob, rKnob * 2.0f, rKnob * 2.0f);

    // Chanfrein métallique
    g.setColour (juce::Colour (0xff64748b).withAlpha (0.55f));
    g.drawEllipse (cx - rKnob + 0.8f, cy - rKnob + 0.8f, (rKnob - 0.8f) * 2.0f, (rKnob - 0.8f) * 2.0f, 1.1f);

    // Repère néon bleu avec glow
    juce::Path ptr;
    ptr.addRoundedRectangle (-1.6f, -rKnob + 3.0f, 3.2f, rKnob * 0.64f, 1.4f);
    ptr.applyTransform (juce::AffineTransform::rotation (angle).translated (cx, cy));

    g.setColour (kBlueNeon.withAlpha (0.25f));
    g.strokePath (ptr, juce::PathStrokeType (7.0f));
    g.setColour (kBlueNeon.withAlpha (0.55f));
    g.strokePath (ptr, juce::PathStrokeType (3.5f));
    g.setColour (juce::Colour (0xffe0f2fe));
    g.fillPath (ptr);
}

void DaftLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& b, bool, bool)
{
    const bool on = b.getToggleState();
    auto r = b.getLocalBounds().toFloat().reduced (1.0f);
    const bool isBypass = b.getButtonText().equalsIgnoreCase ("BYPASS");
    const juce::Colour activeCol = isBypass ? kRedBypass : kBlueNeon;

    // Ombre de switch
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.fillRoundedRectangle (r.translated (1.5f, 2.5f), 4.0f);

    // Corps du bouton
    juce::ColourGradient bg (on ? activeCol.darker (1.8f) : juce::Colour (0xff222730), r.getX(), r.getY(),
                           on ? activeCol.darker (2.8f) : juce::Colour (0xff0e1116), r.getX(), r.getBottom(), false);
    g.setGradientFill (bg);
    g.fillRoundedRectangle (r, 4.0f);

    // Bord + lueur active
    if (on)
    {
        g.setColour (activeCol.withAlpha (0.35f));
        g.drawRoundedRectangle (r.expanded (1.5f), 5.0f, 2.5f);
    }
    g.setColour (on ? activeCol : juce::Colour (0xff475569).withAlpha (0.7f));
    g.drawRoundedRectangle (r, 4.0f, 1.3f);

    // LED témoin
    const float ledR = 3.2f;
    const float ledX = r.getX() + 8.0f;
    const float ledY = r.getCentreY();
    g.setColour (on ? activeCol.withAlpha (0.45f) : juce::Colours::transparentBlack);
    g.fillEllipse (ledX - ledR * 1.9f, ledY - ledR * 1.9f, ledR * 3.8f, ledR * 3.8f);
    g.setColour (on ? activeCol : juce::Colour (0xff334155));
    g.fillEllipse (ledX - ledR, ledY - ledR, ledR * 2.0f, ledR * 2.0f);

    g.setColour (on ? juce::Colours::white : kBlueTitle.withAlpha (0.78f));
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawFittedText (b.getButtonText(), b.getLocalBounds().withTrimmedLeft (14), juce::Justification::centred, 1);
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
    g.setColour (juce::Colours::black.withAlpha (0.75f));
    g.fillEllipse (cx - 5.5f, cy - 4.0f, 11.0f, 11.0f);

    juce::ColourGradient grad (juce::Colour (0xff64748b), cx - 3.0f, cy - 3.0f,
                               juce::Colour (0xff181c22), cx + 4.0f, cy + 4.0f, true);
    g.setGradientFill (grad);
    g.fillEllipse (cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);

    g.setColour (juce::Colour (0xff090b0e));
    g.drawLine (cx - 3.5f, cy - 1.5f, cx + 3.5f, cy + 1.5f, 1.5f);
}

void DaftGrungeEditor::drawChassisPanel (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title)
{
    static juce::Image panelTex = createBrushedMetalTexture (460, 660, 0x9e3779b9u, 0.085f, 0.07f);

    // Ombre portée forte pour donner l'effet boîtier sorti de la console
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillRoundedRectangle (r.toFloat().translated (5.0f, 7.0f), 8.0f);

    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (r);
        g.drawImageAt (panelTex, r.getX(), r.getY());

        // Biseau supérieur clair / inférieur sombre
        g.setColour (juce::Colours::white.withAlpha (0.11f));
        g.drawLine (static_cast<float> (r.getX()), static_cast<float> (r.getY()) + 1.0f,
                    static_cast<float> (r.getRight()), static_cast<float> (r.getY()) + 1.0f, 2.0f);
        g.setColour (juce::Colours::black.withAlpha (0.75f));
        g.drawLine (static_cast<float> (r.getX()), static_cast<float> (r.getBottom()) - 1.0f,
                    static_cast<float> (r.getRight()), static_cast<float> (r.getBottom()) - 1.0f, 2.0f);
    }

    g.setColour (juce::Colour (0xff475569).withAlpha (0.8f));
    g.drawRoundedRectangle (r.toFloat(), 8.0f, 1.5f);

    drawGlowText (g, title, { static_cast<float> (r.getX() + 18), static_cast<float> (r.getY() + 7),
                             static_cast<float> (r.getWidth() - 36), 24.0f },
                  16.5f, juce::Colour (0xffe0f2fe), kBlueNeon);

    drawScrew (g, r.getX() + 13.0f, r.getY() + 18.0f);
    drawScrew (g, r.getRight() - 13.0f, r.getY() + 18.0f);
}

void DaftGrungeEditor::drawSubBox (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& title)
{
    static juce::Image subTex = createBrushedMetalTexture (380, 180, 0x243f6a88u, 0.11f, 0.06f);

    g.setColour (juce::Colours::black.withAlpha (0.75f));
    g.fillRoundedRectangle (r.toFloat().translated (2.5f, 4.0f), 6.0f);

    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (r);
        g.drawImageAt (subTex, r.getX(), r.getY());
        g.setColour (juce::Colours::white.withAlpha (0.09f));
        g.drawHorizontalLine (r.getY() + 1, static_cast<float> (r.getX()), static_cast<float> (r.getRight()));
    }

    g.setColour (juce::Colour (0xff38bdf8).withAlpha (0.28f));
    g.drawRoundedRectangle (r.toFloat(), 6.0f, 1.1f);

    drawGlowText (g, title, { static_cast<float> (r.getX() + 6), static_cast<float> (r.getY() + 3),
                             static_cast<float> (r.getWidth() - 12), 17.0f },
                  11.2f, kBlueTitle, kBlueNeon);
}

void DaftGrungeEditor::paint (juce::Graphics& g)
{
    static juce::Image bgTex = createBrushedMetalTexture (1280, 740, 0x517cc1a5u, 0.055f, 0.08f);
    g.drawImageAt (bgTex, 0, 0);

    // Vignette sombre sur les bords
    juce::ColourGradient vig (juce::Colours::transparentBlack, getWidth() * 0.5f, getHeight() * 0.5f,
                              juce::Colours::black.withAlpha (0.68f), 0.0f, 0.0f, true);
    g.setGradientFill (vig);
    g.fillRect (getLocalBounds());

    // Bandeau supérieur
    g.setColour (juce::Colour (0xff0c0f14).withAlpha (0.94f));
    g.fillRect (0, 0, getWidth(), 62);
    g.setColour (kBlueNeon.withAlpha (0.25f));
    g.drawHorizontalLine (61, 0.0f, static_cast<float> (getWidth()));

    drawGlowText (g, "DAFT GRUNGE", { 0.0f, 8.0f, static_cast<float> (getWidth()), 44.0f },
                  34.0f, juce::Colour (0xfff0f9ff), kBlueNeon);

    // 3 boîtiers principaux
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
    drawGlowText (g, "SIGNAL MONITOR", { 414.0f, 104.0f, 452.0f, 18.0f }, 11.2f, kBlueTitle, kBlueNeon);

    juce::Rectangle<float> crt (436, 128, 408, 250);
    juce::ColourGradient crtBg (juce::Colour (0xff0a2236), crt.getCentreX(), crt.getCentreY(),
                              juce::Colour (0xff030910), crt.getX(), crt.getY(), true);
    g.setGradientFill (crtBg);
    g.fillRoundedRectangle (crt, 16.0f);

    // Halo extérieur + cadre CRT
    g.setColour (kBlueNeon.withAlpha (0.22f));
    g.drawRoundedRectangle (crt.expanded (3.0f), 18.0f, 5.0f);
    g.setColour (kBlueTitle.withAlpha (0.75f));
    g.drawRoundedRectangle (crt, 16.0f, 2.5f);

    // Grille CRT + scanlines
    {
        juce::Graphics::ScopedSaveState state (g);
        g.reduceClipRegion (crt.reduced (4.0f).toNearestInt());

        g.setColour (kBlueNeon.withAlpha (0.16f));
        for (int i = 1; i < 6; ++i)
            g.drawHorizontalLine (static_cast<int> (crt.getY() + crt.getHeight() * i / 6.0f), crt.getX(), crt.getRight());
        for (int i = 1; i < 8; ++i)
            g.drawVerticalLine (static_cast<int> (crt.getX() + crt.getWidth() * i / 8.0f), crt.getY(), crt.getBottom());

        g.setColour (juce::Colours::black.withAlpha (0.24f));
        for (int y = static_cast<int> (crt.getY()); y < static_cast<int> (crt.getBottom()); y += 3)
            g.drawHorizontalLine (y, crt.getX(), crt.getRight());

        // Trace rose avec glow multi-couches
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
        g.setColour (kPinkTrace.withAlpha (0.20f));
        g.strokePath (wave, juce::PathStrokeType (11.0f));
        g.setColour (kPinkTrace.withAlpha (0.50f));
        g.strokePath (wave, juce::PathStrokeType (4.5f));
        g.setColour (juce::Colour (0xffffb3e6));
        g.strokePath (wave, juce::PathStrokeType (1.6f));
    }

    // Barres dB segmentées bleu -> violet -> rose
    auto drawMeter = [&](int y, float level, const juce::String& name) {
        drawGlowText (g, name, { 436.0f, static_cast<float> (y), 66.0f, 18.0f }, 10.8f, kBlueTitle, kBlueNeon, juce::Justification::left);

        const int numSegs = 28;
        const float startX = 506.0f;
        const float totalW = 336.0f;
        const float gap = 3.0f;
        const float segW = (totalW - gap * (numSegs - 1)) / numSegs;
        const int activeSegs = juce::jlimit (0, numSegs, static_cast<int> (std::round (juci::jlimit (0.0f, 1.0f, level) * numSegs)));

        for (int s = 0; s < numSegs; ++s)
        {
            const float frac = s / static_cast<float> (numSegs - 1);
            juce::Colour col = (frac < 0.58f)
                ? kBlueNeon.interpolatedWith (kVioletMid, frac / 0.58f)
                : kVioletMid.interpolatedWith (kPinkTrace, (frac - 0.58f) / 0.42f);

            juce::Rectangle<float> seg (startX + s * (segW + gap), static_cast<float> (y) + 2.0f, segW, 14.0f);
            if (s < activeSegs)
            {
                g.setColour (col.withAlpha (0.35f));
                g.fillRoundedRectangle (seg.expanded (1.0f), 2.0f);
                g.setColour (col);
                g.fillRoundedRectangle (seg, 2.0f);
            }
            else
            {
                g.setColour (juce::Colour (0xff10141c));
                g.fillRoundedRectangle (seg, 2.0f);
            }
        }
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
    for (const auto* k : knobs)
    {
        auto b = k->slider.getBounds();
        drawGlowText (g, k->label, { static_cast<float> (b.getX() - 14), static_cast<float> (b.getBottom() - 2),
                                   static_cast<float> (b.getWidth() + 28), 15.0f },
                      9.2f, kBlueTitle, kBlueNeon);
    }
}

void DaftGrungeEditor::resized()
{
    auto place = [](LabeledKnob& k, int x, int y, int w = 64, int h = 64) {
        k.slider.setBounds (x, y, w, h);
    };

    screamerBtn.setBounds (36, 152, 68, 24);
    place (satDrive, 114, 144);  place (satLow, 206, 144);  place (satHigh, 298, 144);
    place (fuzzDrive, 114, 288); place (fuzzLow, 206, 288); place (fuzzHigh, 298, 288);
    place (darkLight, 38, 428);  place (crunchDrive, 114, 428); place (crunchLow, 206, 428); place (crunchHigh, 298, 428);
    place (gate, 46, 578, 72, 72); place (bitcrush, 136, 578, 72, 72); place (mix, 226, 578, 72, 72);
    holdBtn.setBounds (312, 598, 64, 32);

    place (scopeGain, 444, 388, 56, 56);
    place (timebase, 780, 388, 56, 56);
    place (masterIn, 495, 555, 86, 86);
    place (masterOut, 695, 555, 86, 86);
    bypassBtn.setBounds (1140, 18, 110, 26);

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
