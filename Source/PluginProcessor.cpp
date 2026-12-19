#include "PluginProcessor.h"
#include "PluginEditor.h"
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

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("inGain",  "Master Input",  0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("outGain", "Master Output", 0.0f, 2.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("bypass",  "Bypass", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satDrive", "Sat Drive", 0.0f, 1.0f, 0.3f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satLow",   "Sat Low",   20.0f, 2000.0f, 80.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("satHigh",  "Sat High",  1000.0f, 20000.0f, 12000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzDrive", "Fuzz Drive", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzLow",   "Fuzz Low",   20.0f, 2000.0f, 150.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("fuzzHigh",  "Fuzz High",  1000.0f, 20000.0f, 8000.0f));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchDrive", "Crunch Drive", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchLow",   "Crunch Low",   20.0f, 2000.0f, 200.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("crunchHigh",  "Crunch High",  1000.0f, 20000.0f, 6000.0f));

    p.push_back (std::make_unique<juce::AudioParameterBool>  ("screamer",  "Screamer", false));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("darkLight", "Dark/Light", -1.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("gate",      "Gate", 0.0f, 0.5f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("bitcrush",  "Bitcrush", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("mix",       "Dry/Wet", 0.0f, 1.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>  ("hold",      "Hold", false));

    p.push_back (std::make_unique<juce::AudioParameterFloat> ("killSpeed",   "Killswitch Speed", 0.0f, 20.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchDepth",  "Pitch Depth", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("pitchSpeed",  "Pitch Speed", 0.1f, 12.0f, 2.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("revDuration", "Reverse Duration", 0.0f, 2.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceRate",  "Trance Rate", 0.0f, 16.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tranceDepth", "Trance Depth", 0.0f, 1.0f, 0.8f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("stutterRate", "Stutter Rate", 0.0f, 1.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("reduxDecim",  "Sample Redux", 1.0f, 32.0f, 1.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat> ("tapeStop",    "Tape Stop", 0.0f, 1.0f, 0.0f));

    return { p.begin(), p.end() };
}

void DaftGrungeProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, static_cast<juce::uint32> (samplesPerBlock), 2 };

    screamerFilter.prepare (spec);
    toneFilter.prepare (spec);

    revBuffer.assign (static_cast<size_t> (sampleRate * 2.5), 0.0f);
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

    float inGain   = apvts.getRawParameterValue ("inGain")->load();
    float outGain  = apvts.getRawParameterValue ("outGain")->load();
    float mix      = apvts.getRawParameterValue ("mix")->load();
    float gateThr  = apvts.getRawParameterValue ("gate")->load();
    float bitcrush = apvts.getRawParameterValue ("bitcrush")->load();

    float satDrive    = apvts.getRawParameterValue ("satDrive")->load();
    float fuzzDrive   = apvts.getRawParameterValue ("fuzzDrive")->load();
    float crunchDrive = apvts.getRawParameterValue ("crunchDrive")->load();
    bool screamer     = apvts.getRawParameterValue ("screamer")->load() > 0.5f;
    float darkLight   = apvts.getRawParameterValue ("darkLight")->load();

    float killSpeed   = apvts.getRawParameterValue ("killSpeed")->load();
    float tranceRate  = apvts.getRawParameterValue ("tranceRate")->load();
    float tranceDepth = apvts.getRawParameterValue ("tranceDepth")->load();
    float decim       = apvts.getRawParameterValue ("reduxDecim")->load();
    float revDur      = apvts.getRawParameterValue ("revDuration")->load();

    *screamerFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (
        currentSampleRate, 720.0f, 1.4f, screamer ? juce::Decibels::decibelsToGain (6.0f) : 1.0f);
    *toneFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (
        currentSampleRate, 2200.0f, 0.7f, juce::Decibels::decibelsToGain (darkLight * 6.0f));

    float peakIn = 0.0f;
    float peakOut = 0.0f;
    int revLen = static_cast<int> (revDur * currentSampleRate);

    for (int i = 0; i < numSamples; ++i)
    {
        float sampleL = buffer.getSample (0, i) * inGain;
        float sampleR = (numChannels > 1 ? buffer.getSample (1, i) : sampleL) * inGain;
        float monoIn  = 0.5f * (sampleL + sampleR);

        peakIn = juce::jmax (peakIn, std::abs (monoIn));

        float absIn = std::abs (monoIn);
        gateEnv = 0.995f * gateEnv + 0.005f * absIn;
        float gateGain = (gateThr > 0.001f && gateEnv < gateThr) ? 0.0f : 1.0f;

        float dry = monoIn;
        float sat = std::tanh (monoIn * (1.0f + satDrive * 8.0f));
        float fuzz = juce::jlimit (-1.0f, 1.0f, monoIn * (1.0f + fuzzDrive * 25.0f));
        float crunch = std::atan (monoIn * (1.0f + crunchDrive * 12.0f)) * 0.85f;

        float sumDrive = satDrive + fuzzDrive + crunchDrive;
        float distSum = (sumDrive < 0.001f) ? monoIn : ((sat * satDrive + fuzz * fuzzDrive + crunch * crunchDrive) / sumDrive);

        if (bitcrush > 0.01f)
        {
            float steps = 32.0f - bitcrush * 26.0f;
            distSum = std::round (distSum * steps) / steps;
        }

        if (decim > 1.5f)
        {
            if (reduxCounter++ >= static_cast<int> (decim))
            {
                reduxHold = distSum;
                reduxCounter = 0;
            }
            distSum = reduxHold;
        }

        if (revLen > 128 && !revBuffer.empty())
        {
            revBuffer[revWritePos] = distSum;
            revWritePos = (revWritePos + 1) % revLen;
            if (++revBlockCounter >= revLen)
            {
                revPlayingBack = !revPlayingBack;
                revBlockCounter = 0;
                revReadPos = revLen - 1;
            }
            if (revPlayingBack)
            {
                distSum = revBuffer[revReadPos];
                revReadPos = (revReadPos - 1 + revLen) % revLen;
            }
        }

        float fxGain = gateGain;
        if (killSpeed > 0.05f)
        {
            killPhase += killSpeed / currentSampleRate;
            if (killPhase >= 1.0) killPhase -= 1.0;
            fxGain *= (killPhase < 0.5) ? 1.0f : 0.0f;
        }

        if (tranceRate > 0.05f)
        {
            gatePhase += tranceRate / currentSampleRate;
            if (gatePhase >= 1.0) gatePhase -= 1.0;
            float step = (std::sin (gatePhase * juce::MathConstants<double>::twoPi) > 0.0) ? 1.0f : (1.0f - tranceDepth);
            fxGain *= step;
        }

        float wet = distSum * fxGain;
        float out = (dry * (1.0f - mix) + wet * mix) * outGain;

        buffer.setSample (0, i, out);
        if (numChannels > 1)
            buffer.setSample (1, i, out);

        peakOut = juce::jmax (peakOut, std::abs (out));

        int pos = scopeWritePos.load();
        scopeData[pos] = out;
        scopeWritePos.store ((pos + 1) % scopeSize);
    }

    inputPeak.store (peakIn);
    outputPeak.store (peakOut);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    screamerFilter.process (context);
    toneFilter.process (context);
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
