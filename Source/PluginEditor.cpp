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
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    static constexpr int scopeSize = 512;
    std::array<float, scopeSize> scopeData {};
    std::atomic<int> scopeWritePos { 0 };
    std::atomic<float> inputPeak { 0.0f };
    std::atomic<float> outputPeak { 0.0f };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    struct BandFilters
    {
        juce::dsp::IIR::Filter<float> lowL, lowR, highL, highR;
        void prepare (double sr);
        void update (double sr, float lowHz, float highHz);
        void process (float& l, float& r);
    };

    BandFilters satFilters, fuzzFilters, crunchFilters;
    juce::dsp::IIR::Filter<float> screamerL, screamerR;
    juce::dsp::IIR::Filter<float> toneL, toneR;

    double currentSampleRate = 44100.0;

    // Modulation & Glitch states
    double killPhase = 0.0;
    double pitchPhase = 0.0;
    double trancePhase = 0.0;
    double scratchPhase = 0.0;
    double grainPhase = 0.0;
    float gateEnv = 0.0f;
    float holdSampleL = 0.0f, holdSampleR = 0.0f;

    // Delay / Reverse / Stutter / Tape Stop / Grain buffers
    std::vector<float> delayL, delayR;
    int delayWritePos = 0;

    std::vector<float> revL, revR;
    int revWritePos = 0, revReadPos = 0, revCounter = 0;
    bool revPlaying = false;

    std::vector<float> stutterL, stutterR;
    int stutterWrite = 0, stutterRead = 0;
    bool stutterLocked = false;

    float tapeSpeedEnv = 1.0f;
    float reduxHoldL = 0.0f, reduxHoldR = 0.0f;
    int reduxCounter = 0;
    int bitSlipCounter = 0;
    uint32_t rngState = 0x13572468u;

    float nextNoise();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeProcessor)
};
