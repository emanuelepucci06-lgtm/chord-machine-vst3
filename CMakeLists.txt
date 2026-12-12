cmake_minimum_required(VERSION 3.22)
project(CHORD_MACHINE VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(CHORD_MACHINE
    COMPANY_NAME "ChordMachine"
    PLUGIN_MANUFACTURER_CODE Chrd
    PLUGIN_CODE ChM1
    FORMATS VST3
    PRODUCT_NAME "CHORD MACHINE"
    IS_SYNTH FALSE
    IS_MIDI_EFFECT FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
)

juce_generate_juce_header(CHORD_MACHINE)

target_sources(CHORD_MACHINE PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_link_libraries(CHORD_MACHINE PRIVATE
    juce::juce_audio_utils
    juce::juce_audio_processors
)

target_compile_features(CHORD_MACHINE PRIVATE cxx_std_17)
