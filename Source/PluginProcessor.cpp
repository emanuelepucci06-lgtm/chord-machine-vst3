
#include "PluginProcessor.h"
#include "PluginEditor.h"

ChordMachineProcessor::ChordMachineProcessor()
    : juce::AudioProcessor(
        BusesProperties()
            .withInput("Input", juce::AudioChannelSet::stereo(), true)
            .withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

void ChordMachineProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    buffer.clear();

    static constexpr int padFirstNote = 36;
    static constexpr int padLastNote = 43;

    static constexpr int intervals[8][5] = {
        {0, 4, 7, -1, -1},
        {0, 3, 7, -1, -1},
        {0, 4, 7, 11, -1},
        {0, 3, 7, 10, -1},
        {0, 4, 7, 11, 14},
        {0, 3, 7, 10, 14},
        {0, 5, 7, -1, -1},
        {0, 4, 7, 14, -1}
    };

    static constexpr int chordSizes[8] = {
        3, 3, 4, 4, 5, 5, 3, 4
    };

    juce::MidiBuffer output;

    for (const auto metadata : midiMessages)
    {
        const auto message = metadata.getMessage();
        const int note = message.getNoteNumber();
        const int channel = message.getChannel();
        const int position = metadata.samplePosition;

        if (message.isNoteOn())
        {
            if (note >= padFirstNote && note <= padLastNote)
            {
                selectedChord = note - padFirstNote;
                continue;
            }

            ActiveNote active;
            active.channel = channel;
            active.inputNote = note;

            const int chord = juce::jlimit(0, 7, selectedChord);

            for (int i = 0; i < chordSizes[chord]; ++i)
            {
                const int chordNote = note + intervals[chord][i];

                if (chordNote >= 0 && chordNote <= 127)
                {
                    active.outputNotes.push_back(chordNote);

                    output.addEvent(
                        juce::MidiMessage::noteOn(
                            channel, chordNote, message.getVelocity()),
                        position);
                }
            }

            activeNotes.push_back(std::move(active));
        }
        else if (message.isNoteOff())
        {
            if (note >= padFirstNote && note <= padLastNote)
                continue;

            for (auto it = activeNotes.begin(); it != activeNotes.end(); ++it)
            {
                if (it->channel == channel && it->inputNote == note)
                {
                    for (int chordNote : it->outputNotes)
                    {
                        output.addEvent(
                            juce::MidiMessage::noteOff(channel, chordNote),
                            position);
                    }

                    activeNotes.erase(it);
                    break;
                }
            }
        }
        else
        {
            output.addEvent(message, position);
        }
    }

    midiMessages.swapWith(output);
}

juce::AudioProcessorEditor* ChordMachineProcessor::createEditor()
{
    return new ChordMachineEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ChordMachineProcessor();
}
