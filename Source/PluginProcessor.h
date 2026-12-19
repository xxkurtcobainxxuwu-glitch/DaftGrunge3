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

    // FFT pour l'analyseur de spectre
    static constexpr int fftOrder = 9;
    static constexpr int fftSize = 1 << fftOrder;
    std::array<float, fftSize> fftData {};
    std::array<float, fftSize / 2> spectrumBins {};
    std::atomic<bool> nextFFTBlockAvailable { false };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    struct CustomFilter
    {
        juce::dsp::IIR::Filter<float> lpL, lpR, hpL, hpR;
        void prepare (double sr) {
            juce::dsp::ProcessSpec spec { sr, 512, 1 };
            lpL.prepare (spec); lpR.prepare (spec);
            hpL.prepare (spec); hpR.prepare (spec);
        }
        void update (double sr, float hpHz, float lpHz) {
            auto hp = juce::dsp::IIR::Coefficients<float>::makeHighPass (sr, hpHz);
            auto lp = juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, lpHz);
            *hpL.coefficients = *hp; *hpR.coefficients = *hp;
            *lpL.coefficients = *lp; *lpR.coefficients = *lp;
        }
        void process (float& l, float& r) {
            l = lpL.processSample (hpL.processSample (l));
            r = lpR.processSample (hpR.processSample (r));
        }
    };

    CustomFilter satFilt, fuzzFilt, crunchFilt, bitcrushFilt;

    double currentSampleRate = 44100.0;

    // Saturation Modes
    juce::dsp::IIR::Filter<float> candyFilterL, candyFilterR;
    juce::dsp::IIR::Filter<float> devilFilterL, devilFilterR;

    // Wobble & EchoBoy buffers
    double wobblePhase = 0.0;
    std::vector<float> echoBufferL, echoBufferR;
    int echoWritePos = 0;

    // Glitch states
    double killPhase = 0.0;
    double pitchPhase = 0.0;
    double trancePhase = 0.0;
    double scratchPhase = 0.0;
    std::vector<float> revL, revR;
    int revWritePos = 0, revReadPos = 0, revCounter = 0;
    bool revPlaying = false;

    std::vector<float> stutterL, stutterR;
    int stutterWrite = 0, stutterRead = 0;
    bool stutterLocked = false;
    float tapeSpeedEnv = 1.0f;

    std::vector<float> delayL, delayR;
    int delayWritePos = 0;

    // FFT Temp buffers
    juce::dsp::FFT fft { fftOrder };
    std::array<float, fftSize * 2> fftWorkBuffer {};
    int fftFifoIndex = 0;
    std::array<float, fftSize> fftFifo {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DaftGrungeProcessor)
};
