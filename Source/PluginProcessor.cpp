#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

void DaftGrungeProcessor::BandFilters::prepare (double sr)
{
    juce::dsp::ProcessSpec spec { sr, 512, 1 };
    lowL.prepare (spec);  lowR.prepare (spec);
    highL.prepare (spec); highR.prepare (spec);
    update (sr, 80.0f, 12000.0f);
}

void DaftGrungeProcessor::BandFilters::update (double sr, float lowHz, float highHz)
{
    auto hp = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, juce::jlimit (20.0f, 4000.0f, lowHz));
    auto lp = juce::dsp::IIR::Coefficients<float>::makeLowPass  (sr, juce::jlimit (400.0f, 20000.0f, highHz));
    *lowL.coefficients  = *hp; *lowR.coefficients  = *hp;
    *highL.coefficients = *lp; *highR.coefficients = *lp;
}

void DaftGrungeProcessor::BandFilters::process (float& l, float& r)
{
    l = highL.processSample (lowL.processSample (l));
    r = highR.processSample (lowR.processSample (r));
}

DaftGrungeProcessor::DaftGrungeProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout DaftGrungeProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    // Master & Monitor
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("inGain",    "Master Input",  0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("outGain",   "Master Output", 0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scopeGain", "Scope Gain",    0.2f, 4.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("timebase",  "Timebase",      0.2f, 4.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",    "Bypass", false));

    // Distortion Sculpt
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("screamer",    "Screamer", false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satDrive",    "Sat Drive", 0.0f, 1.0f, 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satLow",      "Sat Low Cut", 20.0f, 2000.0f, 80.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satHigh",     "Sat High Cut", 1000.0f, 20000.0f, 14000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzDrive",   "Fuzz Drive", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzLow",     "Fuzz Low Cut", 20.0f, 2000.0f, 120.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzHigh",    "Fuzz High Cut", 1000.0f, 20000.0f, 9000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("darkLight",   "Dark / Light", -1.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchDrive", "Crunch Drive", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchLow",   "Crunch Low Cut", 20.0f, 2000.0f, 180.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchHigh",  "Crunch High Cut", 1000.0f, 20000.0f, 7000.0f));

    // Tone & Dynamics
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("gate",     "Gate", 0.0f, 0.5f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitcrush", "Bitcrush", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("mix",      "Dry / Wet", 0.0f, 1.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("hold",     "Hold", false));

    // Cut & Glitch Modulation
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("killSpeed",   "Kill Speed", 0.0f, 24.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("killEngage",  "Kill Engage", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchDepth",  "Pitch Depth", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchSpeed",  "Pitch Speed", 0.1f, 16.0f, 2.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revDuration", "Rev Duration", 0.0f, 1.5f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("revTrigger",  "Rev Trigger", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceRate",  "Trance Rate", 0.0f, 20.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceDepth", "Trance Depth", 0.0f, 1.0f, 0.8f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stutterRate", "Stutter Rate", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stutterGrid", "Stutter Grid", 0.0f, 1.0f, 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("stutterFreeze","Stutter Freeze", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reduxDecim",  "Decimate", 1.0f, 32.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reduxCrush",  "Crush", 0.0f, 1.0f, 0.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tapeSpeed",   "Tape Speed", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("tapeBrake",   "Tape Brake", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchRate",   "Scratch Rate", 0.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchDrift",  "Scratch Drift", 0.0f, 1.0f, 0.2f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchJitter", "Scratch Jitter", 0.0f, 1.0f, 0.1f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("grainSize",    "Grain Size", 0.0f, 1.0f, 0.25f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("grainDensity", "Grain Density", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("grainScatter", "Grain Scatter", 0.0f, 1.0f, 0.2f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitSlip",   "Bit Slip", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitOffset", "Bit Offset", 0.0f, 1.0f, 0.0f));

    return { p.begin(), p.end() };
}

float DaftGrungeProcessor::nextNoise()
{
    rngState = rngState * 1664525u + 1013904223u;
    return (static_cast<float> (rngState >> 8) / 8388608.0f) - 1.0f;
}

void DaftGrungeProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 1 };

    satFilters.prepare (sampleRate);
    fuzzFilters.prepare (sampleRate);
    crunchFilters.prepare (sampleRate);

    screamerL.prepare (spec); screamerR.prepare (spec);
    toneL.prepare (spec);     toneR.prepare (spec);

    const size_t maxBuf = static_cast<size_t> (sampleRate * 2.0);
    delayL.assign (maxBuf, 0.0f); delayR.assign (maxBuf, 0.0f);
    revL.assign (maxBuf, 0.0f);   revR.assign (maxBuf, 0.0f);

    const size_t stBuf = static_cast<size_t> (sampleRate * 0.5);
    stutterL.assign (stBuf, 0.0f); stutterR.assign (stBuf, 0.0f);
}

bool DaftGrungeProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void DaftGrungeProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    if (apvts.getRawParameterValue ("bypass")->load() > 0.5f)
        return;

    const int numChannels = buffer.getNumChannels();
    const int numSamples  = buffer.getNumSamples();

    auto val = [&](const char* id) { return apvts.getRawParameterValue (id)->load(); };

    const float inGain = val ("inGain"), outGain = val ("outGain");
    const float scopeGain = val ("scopeGain"), timebase = val ("timebase");
    const float mix = val ("mix"), gateThr = val ("gate"), bitcrush = val ("bitcrush");
    const bool hold = val ("hold") > 0.5f;

    const bool screamer = val ("screamer") > 0.5f;
    const float satDrive = val ("satDrive"), fuzzDrive = val ("fuzzDrive"), crunchDrive = val ("crunchDrive");
    const float darkLight = val ("darkLight");

    satFilters.update (currentSampleRate, val ("satLow"), val ("satHigh"));
    fuzzFilters.update (currentSampleRate, val ("fuzzLow"), val ("fuzzHigh"));
    crunchFilters.update (currentSampleRate, val ("crunchLow"), val ("crunchHigh"));

    auto screamCoeff = juce::dsp::IIR::Coefficients<float>::makePeakFilter (
        currentSampleRate, 720.0f, 1.4f, screamer ? juce::Decibels::decibelsToGain (7.0f) : 1.0f);
    auto toneCoeff = juce::dsp::IIR::Coefficients<float>::makeHighShelf (
        currentSampleRate, 2200.0f, 0.7f, juce::Decibels::decibelsToGain (darkLight * 7.0f));
    *screamerL.coefficients = *screamCoeff; *screamerR.coefficients = *screamCoeff;
    *toneL.coefficients = *toneCoeff;         *toneR.coefficients = *toneCoeff;

    const float killSpeed = val ("killSpeed");
    const bool killEngage = val ("killEngage") > 0.5f;
    const float pitchDepth = val ("pitchDepth"), pitchSpeed = val ("pitchSpeed");
    const float revDur = val ("revDuration");
    const bool revTrig = val ("revTrigger") > 0.5f;
    const float tranceRate = val ("tranceRate"), tranceDepth = val ("tranceDepth");
    const float stutterRate = val ("stutterRate"), stutterGrid = val ("stutterGrid");
    const bool stutterFreeze = val ("stutterFreeze") > 0.5f;
    const float decim = val ("reduxDecim"), reduxCrush = val ("reduxCrush");
    const float tapeSpeed = val ("tapeSpeed");
    const bool tapeBrake = val ("tapeBrake") > 0.5f;
    const float scratchRate = val ("scratchRate"), scratchDrift = val ("scratchDrift"), scratchJitter = val ("scratchJitter");
    const float grainSize = val ("grainSize"), grainDensity = val ("grainDensity"), grainScatter = val ("grainScatter");
    const float bitSlip = val ("bitSlip"), bitOffset = val ("bitOffset");

    const int delaySize = static_cast<int> (delayL.size());
    const int stutterSize = static_cast<int> (stutterL.size());
    const int revLen = juce::jlimit (128, static_cast<int> (revL.size()) - 1, static_cast<int> (revDur * currentSampleRate));

    const float targetTape = tapeBrake ? 0.02f : (1.0f - tapeSpeed * 0.65f);
    float peakIn = 0.0f, peakOut = 0.0f;
    int scopeStride = juce::jmax (1, static_cast<int> (1.0f / timebase));

    for (int i = 0; i < numSamples; ++i)
    {
        float l = buffer.getSample (0, i) * inGain;
        float r = (numChannels > 1 ? buffer.getSample (1, i) : l) * inGain;
        peakIn = juce::jmax (peakIn, std::max (std::abs (l), std::abs (r)));

        const float dryL = l, dryR = r;

        if (hold)
        {
            if (std::abs (l) > 0.03f || std::abs (r) > 0.03f) { holdSampleL = l; holdSampleR = r; }
            l = holdSampleL; r = holdSampleR;
        }

        // Gate
        float envIn = 0.5f * (std::abs (l) + std::abs (r));
        gateEnv = 0.996f * gateEnv + 0.004f * envIn;
        const float gateGain = (gateThr > 0.001f && gateEnv < gateThr) ? 0.0f : 1.0f;

        // 3 Parallel Distortion Engines with Low/High Cut
        float sL = l, sR = r; satFilters.process (sL, sR);
        sL = std::tanh (sL * (1.0f + satDrive * 9.0f));
        sR = std::tanh (sR * (1.0f + satDrive * 9.0f));

        float fL = l, fR = r; fuzzFilters.process (fL, fR);
        fL = juce::jlimit (-1.0f, 1.0f, fL * (1.0f + fuzzDrive * 28.0f));
        fR = juce::jlimit (-1.0f, 1.0f, fR * (1.0f + fuzzDrive * 28.0f));

        float cL = l, cR = r; crunchFilters.process (cL, cR);
        cL = std::atan (cL * (1.0f + crunchDrive * 14.0f)) * 0.85f;
        cR = std::atan (cR * (1.0f + crunchDrive * 14.0f)) * 0.85f;

        const float sumD = satDrive + fuzzDrive + crunchDrive;
        float dL = (sumD < 0.001f) ? l : (sL * satDrive + fL * fuzzDrive + cL * crunchDrive) / sumD;
        float dR = (sumD < 0.001f) ? r : (sR * satDrive + fR * fuzzDrive + cR * crunchDrive) / sumD;

        // Bitcrush + Bit Slip
        const float totalCrush = juce::jlimit (0.0f, 1.0f, bitcrush + reduxCrush * 0.6f + bitSlip * 0.35f);
        if (totalCrush > 0.01f)
        {
            const float steps = 32.0f - totalCrush * 27.0f;
            const float shift = bitOffset * 0.12f;
            dL = std::round ((dL + shift) * steps) / steps - shift;
            dR = std::round ((dR + shift) * steps) / steps - shift;
        }
        if (bitSlip > 0.05f && ++bitSlipCounter > static_cast<int> ((1.1f - bitSlip) * 320.0f) + 16)
        {
            std::swap (dL, dR);
            bitSlipCounter = 0;
        }

        // Sample Redux (Decimate)
        if (decim > 1.5f)
        {
            if (reduxCounter++ >= static_cast<int> (decim))
            {
                reduxHoldL = dL; reduxHoldR = dR;
                reduxCounter = 0;
            }
            dL = reduxHoldL; dR = reduxHoldR;
        }

        // Delay line for Pitch Mod / Tape Stop / Buffer Scratch
        delayL[delayWritePos] = dL;
        delayR[delayWritePos] = dR;
        tapeSpeedEnv += (targetTape - tapeSpeedEnv) * 0.0015f;

        pitchPhase += pitchSpeed / currentSampleRate;
        scratchPhase += scratchRate / currentSampleRate;
        const float modDelayMs = 12.0f
            + std::sin (pitchPhase * juce::MathConstants<double>::twoPi) * pitchDepth * 10.0f
            + std::sin (scratchPhase * juce::MathConstants<double>::twoPi + nextNoise() * scratchJitter) * scratchDrift * 18.0f;
        const float readOffset = juce::jlimit (4.0f, static_cast<float> (delaySize - 4),
                                               (modDelayMs * 0.001f * static_cast<float> (currentSampleRate)) / juce::jmax (0.05f, tapeSpeedEnv));
        const int rIdx = (delayWritePos - static_cast<int> (readOffset) + delaySize) % delaySize;
        if (pitchDepth > 0.01f || tapeSpeed > 0.01f || tapeBrake || scratchRate > 0.05f)
        {
            const float blend = juce::jlimit (0.0f, 1.0f, pitchDepth + tapeSpeed * 0.7f + (tapeBrake ? 0.9f : 0.0f) + (scratchRate > 0.05f ? 0.65f : 0.0f));
            dL = dL * (1.0f - blend) + delayL[rIdx] * blend;
            dR = dR * (1.0f - blend) + delayR[rIdx] * blend;
        }
        delayWritePos = (delayWritePos + 1) % delaySize;

        // Reverse
        if ((revDur > 0.02f || revTrig) && delaySize > 0)
        {
            revL[revWritePos] = dL; revR[revWritePos] = dR;
            revWritePos = (revWritePos + 1) % revLen;
            if (++revCounter >= revLen) { revPlaying = !revPlaying; revCounter = 0; revReadPos = revLen - 1; }
            if (revPlaying)
            {
                dL = revL[revReadPos]; dR = revR[revReadPos];
                revReadPos = (revReadPos - 1 + revLen) % revLen;
            }
        }

        // Stutter
        const int loopLen = juce::jlimit (256, stutterSize - 1, static_cast<int> ((0.03f + stutterGrid * 0.25f) * currentSampleRate));
        if (!stutterFreeze && !stutterLocked)
        {
            stutterL[stutterWrite] = dL; stutterR[stutterWrite] = dR;
            stutterWrite = (stutterWrite + 1) % loopLen;
        }
        if (stutterRate > 0.05f || stutterFreeze)
        {
            stutterLocked = stutterFreeze;
            dL = stutterL[stutterRead]; dR = stutterR[stutterRead];
            stutterRead = (stutterRead + 1) % loopLen;
        }

        // Grain Cloud
        if (grainDensity > 0.02f)
        {
            grainPhase += (4.0f + grainDensity * 28.0f) / currentSampleRate;
            const float win = 0.5f - 0.5f * std::cos (juce::MathConstants<double>::twoPi * (grainPhase - std::floor (grainPhase)));
            const int gOffset = static_cast<int> ((0.02f + grainSize * 0.35f + nextNoise() * grainScatter * 0.1f) * currentSampleRate);
            const int gIdx = (delayWritePos - juce::jlimit (16, delaySize - 2, gOffset) + delaySize) % delaySize;
            dL += delayL[gIdx] * win * grainDensity * 0.45f;
            dR += delayR[gIdx] * win * grainDensity * 0.45f;
        }

        // Killswitch & Trance Gate
        float gain = gateGain;
        if (killEngage || killSpeed > 0.05f)
        {
            const float spd = killEngage ? juce::jmax (8.0f, killSpeed) : killSpeed;
            killPhase += spd / currentSampleRate;
            if (killPhase >= 1.0) killPhase -= 1.0;
            gain *= (killPhase < 0.5) ? 1.0f : 0.0f;
        }
        if (tranceRate > 0.05f)
        {
            trancePhase += tranceRate / currentSampleRate;
            if (trancePhase >= 1.0) trancePhase -= 1.0;
            gain *= (std::sin (trancePhase * juce::MathConstants<double>::twoPi) > 0.0) ? 1.0f : (1.0f - tranceDepth);
        }

        float outL = (dryL * (1.0f - mix) + dL * gain * mix) * outGain;
        float outR = (dryR * (1.0f - mix) + dR * gain * mix) * outGain;

        outL = toneR.processSample (screamerR.processSample (outR)) * 0.0f + toneL.processSample (screamerL.processSample (outL));
        outR = toneR.processSample (screamerR.processSample (outR));

        buffer.setSample (0, i, outL);
        if (numChannels > 1) buffer.setSample (1, i, outR);

        peakOut = juce::jmax (peakOut, std::max (std::abs (outL), std::abs (outR)));

        if (i % scopeStride == 0)
        {
            const int pos = scopeWritePos.load();
            scopeData[pos] = juce::jlimit (-1.0f, 1.0f, 0.5f * (outL + outR) * scopeGain);
            scopeWritePos.store ((pos + 1) % scopeSize);
        }
    }

    inputPeak.store (peakIn);
    outputPeak.store (peakOut);
}

juce::AudioProcessorEditor* DaftGrungeProcessor::createEditor()
{
    return new DaftGrungeEditor (*this);
}

void DaftGrungeProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void DaftGrungeProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DaftGrungeProcessor();
}
