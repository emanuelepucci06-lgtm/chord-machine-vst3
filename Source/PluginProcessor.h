#pragma once
#include <JuceHeader.h>
#include <array>
#include <vector>

class ChordMachineProcessor : public juce::AudioProcessor
{
public:
    ChordMachineProcessor();
    ~ChordMachineProcessor() override = default;

    void prepareToPlay(double, int) override {}
    void releaseResources() override {}

bool isBusesLayoutSupported(const BusesLayout& layouts) const override
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "CHORD MACHINE"; }

    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }

    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override {}
    void setStateInformation(const void*, int) override {}

private:
    int selectedChord = 1;

    struct ActiveNote
    {
        int channel = 1;
        int inputNote = 0;
        std::vector<int> outputNotes;
    };

    std::vector<ActiveNote> activeNotes;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChordMachineProcessor)
};
