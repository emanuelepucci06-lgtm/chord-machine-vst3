#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class ChordMachineEditor : public juce::AudioProcessorEditor
{
public:
    explicit ChordMachineEditor(ChordMachineProcessor&);
    ~ChordMachineEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ChordMachineProcessor& processor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ChordMachineEditor)
};
