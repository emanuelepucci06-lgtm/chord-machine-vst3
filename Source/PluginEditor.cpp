#include "PluginEditor.h"

ChordMachineEditor::ChordMachineEditor(ChordMachineProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(440, 300);
}

void ChordMachineEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(24, 27, 35));

    g.setColour(juce::Colours::white);
    g.setFont(28.0f);
    g.drawText("CHORD MACHINE", 20, 20, 400, 45,
               juce::Justification::centred);

    g.setFont(15.0f);
    g.setColour(juce::Colour(180, 190, 210));
    g.drawText("Choose chord quality with your Arturia pads",
               20, 85, 400, 30, juce::Justification::centred);

    const juce::String names[8] = {
        "MAJOR", "MINOR", "MAJ7", "MIN7",
        "MAJ9", "MIN9", "SUS4", "ADD9"
    };

    for (int i = 0; i < 8; ++i)
    {
        const int x = 20 + (i % 4) * 100;
        const int y = 135 + (i / 4) * 55;

        g.setColour(juce::Colour(55, 65, 85));
        g.fillRoundedRectangle((float)x, (float)y, 92.0f, 42.0f, 7.0f);

        g.setColour(juce::Colours::white);
        g.setFont(13.0f);
        g.drawText(names[i], x, y, 92, 42,
                   juce::Justification::centred);
    }
}

void ChordMachineEditor::resized()
{
}
