#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <algorithm>
#include <cmath>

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

    // Global
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",    "Bypass",        false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("inGain",    "Master Input",  0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("outGain",   "Master Output", 0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scopeGain", "Scope Gain",    0.1f, 4.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("timebase",  "Timebase",      0.2f, 4.0f, 1.0f));

    // Distortion Sculpt
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("screamer", "Screamer",    false));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("modeCandy","Candy Mode",  false));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("modeDevil","Devil Mode",  false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satDrive", "Sat Drive",    0.0f, 1.0f, 0.35f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satLow",   "Sat Low Cut",  20.0f, 800.0f, 20.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satHigh",  "Sat High Cut", 800.0f, 20000.0f, 20000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzDrive", "Fuzz Drive",    0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzLow",   "Fuzz Low Cut",  20.0f, 800.0f, 20.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzHigh",  "Fuzz High Cut", 800.0f, 20000.0f, 20000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchDrive", "Crunch Drive",    0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchLow",   "Crunch Low Cut",  20.0f, 800.0f, 20.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchHigh",  "Crunch High Cut", 800.0f, 20000.0f, 20000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitcDrive", "Bitcrusher Drive", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitcLow",   "Bitcrush Low Cut", 20.0f, 800.0f, 20.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitcHigh",  "Bitcrush High Cut", 800.0f, 20000.0f, 20000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("darkLight",  "Dark / Light", -1.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("mix",        "Dry / Wet",    0.0f, 1.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("punchDrive", "Punch / Drive",0.0f, 1.0f, 0.0f));

    // Cut & Glitch Modulation
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("killSpeed",  "Kill Speed",  0.0f, 24.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("killEngage", "Kill Engage", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchDepth", "Pitch Depth", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchSpeed", "Pitch Speed", 0.1f, 16.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchDrift", "Pitch Drift", 0.0f, 1.0f, 0.2f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revDuration", "Rev Duration", 0.0f, 1.5f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("revTrigger",  "Rev Trigger",  false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceRate",  "Trance Rate",  0.0f, 20.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceDepth", "Trance Depth", 0.0f, 1.0f, 0.8f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stutterRate",   "Stutter Rate",   0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stutterGrid",   "Stutter Grid",   0.0f, 1.0f, 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("stutterFreeze", "Stutter Freeze", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reduxDecim", "Decimate", 1.0f, 32.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reduxCrush", "Crush",    0.0f, 1.0f, 0.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tapeSpeed", "Tape Speed", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("tapeBrake", "Tape Brake", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchRate",   "Scratch Rate",   0.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchDrift",  "Scratch Drift",  0.0f, 1.0f, 0.2f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("scratchJitter", "Scratch Jitter", 0.0f, 1.0f, 0.1f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("wobbleWarp",    "Warp",    0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("wobbleFlutter", "Flutter", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("wobbleWear",    "Wear",    0.0f, 1.0f, 0.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("echoDelay",    "Echo Delay",    0.0f, 1.0f, 0.25f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("echoFeedback", "Echo Feedback", 0.0f, 0.95f, 0.3f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("echoColor",    "Echo Color",    0.0f, 1.0f, 0.5f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("echoStyle",    "Echo Style",    false));

    return { p.begin(), p.end() };
}

void DaftGrungeProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 1 };

    satFilt.prepare (sampleRate);
    fuzzFilt.prepare (sampleRate);
    crunchFilt.prepare (sampleRate);
    bitcrushFilt.prepare (sampleRate);

    candyFilterL.prepare (spec); candyFilterR.prepare (spec);
    devilFilterL.prepare (spec); devilFilterR.prepare (spec);
    toneFilterL.prepare  (spec); toneFilterR.prepare  (spec);

    const size_t maxBuf = static_cast<size_t> (sampleRate * 2.0);
    delayL.assign (maxBuf, 0.0f);      delayR.assign (maxBuf, 0.0f);
    revL.assign (maxBuf, 0.0f);        revR.assign (maxBuf, 0.0f);
    stutterL.assign (maxBuf / 4, 0.0f); stutterR.assign (maxBuf / 4, 0.0f);
    echoBufferL.assign (maxBuf, 0.0f); echoBufferR.assign (maxBuf, 0.0f);

    delayWritePos = 0;
    echoWritePos  = 0;
    tapeSpeedEnv  = 1.0f;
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

    const float inGain    = val ("inGain");
    const float outGain   = val ("outGain");
    const float scopeGain = val ("scopeGain");
    const float timebase  = val ("timebase");
    const float dryWet    = val ("mix");
    const float darkLight = val ("darkLight");
    const float punch     = val ("punchDrive");

    const bool screamerOn = val ("screamer") > 0.5f;
    const bool candyOn    = val ("modeCandy") > 0.5f;
    const bool devilOn    = val ("modeDevil") > 0.5f;

    const float satDrive      = val ("satDrive");
    const float fuzzDrive     = val ("fuzzDrive");
    const float crunchDrive   = val ("crunchDrive");
    const float bitcrushDrive = val ("bitcDrive");

    satFilt.update      (currentSampleRate, val ("satLow"),    val ("satHigh"));
    fuzzFilt.update     (currentSampleRate, val ("fuzzLow"),   val ("fuzzHigh"));
    crunchFilt.update   (currentSampleRate, val ("crunchLow"), val ("crunchHigh"));
    bitcrushFilt.update (currentSampleRate, val ("bitcLow"),   val ("bitcHigh"));

    auto candyCoeff = juce::dsp::IIR::Coefficients<float>::makeHighShelf (currentSampleRate, 4000.0f, 0.7f, juce::Decibels::decibelsToGain (7.0f));
    auto devilCoeff = juce::dsp::IIR::Coefficients<float>::makeLowShelf  (currentSampleRate, 140.0f,  0.8f, juce::Decibels::decibelsToGain (8.5f));
    auto toneCoeff  = juce::dsp::IIR::Coefficients<float>::makeTiltShelf (currentSampleRate, 1000.0f, 0.7f, juce::Decibels::decibelsToGain (darkLight * 6.0f));

    *candyFilterL.coefficients = *candyCoeff; *candyFilterR.coefficients = *candyCoeff;
    *devilFilterL.coefficients = *devilCoeff; *devilFilterR.coefficients = *devilCoeff;
    *toneFilterL.coefficients  = *toneCoeff;  *toneFilterR.coefficients  = *toneCoeff;

    const float killSpeed  = val ("killSpeed");
    const bool  killEngage = val ("killEngage") > 0.5f;
    const float tranceRate = val ("tranceRate"), tranceDepth = val ("tranceDepth");
    const float tapeSpeed  = val ("tapeSpeed"), tapeBrake = val ("tapeBrake") > 0.5f;
    const float wobbleWarp = val ("wobbleWarp"), wobbleFlutter = val ("wobbleFlutter");
    const float echoDel    = val ("echoDelay"), echoFB = val ("echoFeedback");

    const int delaySize = static_cast<int> (delayL.size());
    const int echoSize  = static_cast<int> (echoBufferL.size());
    const float targetTape = tapeBrake ? 0.02f : (1.0f - tapeSpeed * 0.65f);

    float peakIn = 0.0f, peakOut = 0.0f;
    const int scopeStride = juce::jmax (1, static_cast<int> (1.0f / timebase));

    for (int i = 0; i < numSamples; ++i)
    {
        float l = buffer.getSample (0, i) * inGain;
        float r = (numChannels > 1 ? buffer.getSample (1, i) : l) * inGain;
        peakIn = juce::jmax (peakIn, std::max (std::abs (l), std::abs (r)));

        const float dryL = l, dryR = r;

        // Saturation + modes
        float sL = l, sR = r;
        satFilt.process (sL, sR);
        if (screamerOn) { sL *= 1.35f; sR *= 1.35f; }
        if (candyOn)    { sL = candyFilterL.processSample (sL); sR = candyFilterR.processSample (sR); }
        if (devilOn)    { sL = devilFilterL.processSample (sL); sR = devilFilterR.processSample (sR); }
        sL = std::tanh (sL * (1.0f + satDrive * 12.0f));
        sR = std::tanh (sR * (1.0f + satDrive * 12.0f));

        // Fuzz
        float fL = l, fR = r;
        fuzzFilt.process (fL, fR);
        fL = juce::jlimit (-1.0f, 1.0f, fL * (1.0f + fuzzDrive * 28.0f));
        fR = juce::jlimit (-1.0f, 1.0f, fR * (1.0f + fuzzDrive * 28.0f));

        // Crunch
        float cL = l, cR = r;
        crunchFilt.process (cL, cR);
        cL = std::atan (cL * (1.0f + crunchDrive * 16.0f)) * 0.85f;
        cR = std::atan (cR * (1.0f + crunchDrive * 16.0f)) * 0.85f;

        // Bitcrusher 8-Bit
        float bL = l, bR = r;
        bitcrushFilt.process (bL, bR);
        if (bitcrushDrive > 0.01f)
        {
            const float steps = 32.0f - bitcrushDrive * 26.0f;
            bL = std::round (bL * steps) / steps;
            bR = std::round (bR * steps) / steps;
        }

        const float sumD = satDrive + fuzzDrive + crunchDrive + bitcrushDrive;
        float dL = (sumD < 0.001f) ? l : (sL * satDrive + fL * fuzzDrive + cL * crunchDrive + bL * bitcrushDrive) / sumD;
        float dR = (sumD < 0.001f) ? r : (sR * satDrive + fR * fuzzDrive + cR * crunchDrive + bR * bitcrushDrive) / sumD;

        dL = toneFilterL.processSample (dL);
        dR = toneFilterR.processSample (dR);

        if (punch > 0.01f)
        {
            const float transient = std::abs (dL) - std::abs (l);
            dL += transient * punch * 0.5f;
            dR += transient * punch * 0.5f;
        }

        // Delay Line + Cassette Wobble
        if (delaySize > 0)
        {
            delayL[delayWritePos] = dL;
            delayR[delayWritePos] = dR;
            tapeSpeedEnv += (targetTape - tapeSpeedEnv) * 0.0015f;

            wobblePhase += (0.4 + wobbleFlutter * 3.5) / currentSampleRate;
            const float wobbleMod = static_cast<float> (std::sin (wobblePhase)) * wobbleWarp * 0.012f;
            const float readOff = (40.0f + wobbleMod * static_cast<float> (currentSampleRate)) / juce::jmax (0.05f, tapeSpeedEnv);
            const int rIdx = (delayWritePos - static_cast<int> (readOff) + delaySize) % delaySize;
            if (wobbleWarp > 0.01f || tapeSpeed > 0.01f || tapeBrake)
            {
                dL = delayL[rIdx];
                dR = delayR[rIdx];
            }
            delayWritePos = (delayWritePos + 1) % delaySize;
        }

        // EchoBoy Tape Delay
        if (echoDel > 0.01f && echoSize > 0)
        {
            const int echoTimeSamples = juce::jlimit (1, echoSize - 1, static_cast<int> (echoDel * currentSampleRate * 1.5f));
            const int echoRIdx = (echoWritePos - echoTimeSamples + echoSize) % echoSize;
            const float eL = echoBufferL[echoRIdx];
            const float eR = echoBufferR[echoRIdx];

            echoBufferL[echoWritePos] = dL + eL * echoFB;
            echoBufferR[echoWritePos] = dR + eR * echoFB;
            echoWritePos = (echoWritePos + 1) % echoSize;

            dL = dL * (1.0f - echoDel * 0.45f) + eL * echoDel * 0.5f;
            dR = dR * (1.0f - echoDel * 0.45f) + eR * echoDel * 0.5f;
        }

        // Killswitch & Trance Gate
        float gain = 1.0f;
        if (killEngage || killSpeed > 0.05f)
        {
            killPhase += (killEngage ? juce::jmax (8.0f, killSpeed) : killSpeed) / currentSampleRate;
            if (killPhase >= 1.0) killPhase -= 1.0;
            gain *= (killPhase < 0.5) ? 1.0f : 0.0f;
        }
        if (tranceRate > 0.05f)
        {
            trancePhase += tranceRate / currentSampleRate;
            if (trancePhase >= 1.0) trancePhase -= 1.0;
            gain *= (std::sin (trancePhase * juce::MathConstants<double>::twoPi) > 0.0) ? 1.0f : (1.0f - tranceDepth);
        }

        dL *= gain;
        dR *= gain;

        float outL = (dryL * (1.0f - dryWet) + dL * dryWet) * outGain;
        float outR = (dryR * (1.0f - dryWet) + dR * dryWet) * outGain;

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

    inputPeak.store (juce::jlimit (0.0f, 1.0f, peakIn));
    outputPeak.store (juce::jlimit (0.0f, 1.0f, peakOut));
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

juce::AudioProcessorEditor* DaftGrungeProcessor::createEditor()
{
    return new DaftGrungeEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new DaftGrungeProcessor();
}
