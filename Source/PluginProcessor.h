#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <atomic>
#include <vector>

class DaftGrungeProcessor : public juce::AudioProcessor
{
public:
    DaftGrungeProcessor();
    ~DaftGrungeProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Daft Grunge"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.5; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState apvts;

    static constexpr int scopeSize = 512;
    std::array<float, scopeSize> scopeData {};
    std::atomic<int> scopeWritePos { 0 };
    std::atomic<float> inputPeak { 0.0f };
    std::atomic<float> outputPeak { 0.0f };

private:
    struct CutFilterPair
    {
        juce::dsp::IIR::Filter<float> lowL, lowR, highL, highR;

        void prepare (double sr)
        {
            juce::dsp::ProcessSpec spec { sr, 512, 1 };
            lowL.prepare (spec);  lowR.prepare (spec);
            highL.prepare (spec); highR.prepare (spec);
        }

        void update (double sr, float lowCutHz, float highCutHz)
        {
            const float lowFreq  = juce::jlimit (20.0f, 800.0f, lowCutHz);
            const float highFreq = juce::jlimit (800.0f, 20000.0f, highCutHz);

            auto hp = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, lowFreq, 0.707f);
            auto lp = juce::dsp::IIR::Coefficients<float>::makeLowPass  (sr, highFreq, 0.707f);

            *lowL.coefficients  = *hp; *lowR.coefficients  = *hp;
            *highL.coefficients = *lp; *highR.coefficients = *lp;
        }

        void process (float& l, float& r)
        {
            l = lowL.processSample (l);  r = lowR.processSample (r);
            l = highL.processSample (l); r = highR.processSample (r);
        }
    };

    double currentSampleRate = 44100.0;

    CutFilterPair satFilt, fuzzFilt, crunchFilt, bitcrushFilt;
    juce::dsp::IIR::Filter<float> candyFilterL, candyFilterR;
    juce::dsp::IIR::Filter<float> devilFilterL, devilFilterR;
    juce::dsp::IIR::Filter<float> toneFilterL, toneFilterR;

    std::vector<float> delayL, delayR;
    std::vector<float> revL, revR;
    std::vector<float> stutterL, stutterR;
    std::vector<float> echoBufferL, echoBufferR;

    int delayWritePos = 0;
    int echoWritePos  = 0;
    float tapeSpeedEnv = 1.0f;
    double wobblePhase = 0.0;
    double killPhase   = 0.0;
    double trancePhase = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeProcessor)
};
