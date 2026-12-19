cmake_minimum_required(VERSION 3.22)
project(DaftGrunge VERSION 1.2.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt")
    add_subdirectory(JUCE)
else()
    message(FATAL_ERROR "JUCE submodule not found in JUCE/")
endif()

juce_add_plugin(DaftGrunge
    COMPANY_NAME "VoidAudio"
    BUNDLE_ID "com.VoidAudio.DaftGrunge"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_REQUIRES_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    PLUGIN_MANUFACTURER_CODE Void
    PLUGIN_CODE Dgrg
    FORMATS VST3
    PRODUCT_NAME "Daft Grunge"
)

juce_generate_juce_header(DaftGrunge)

target_sources(DaftGrunge PRIVATE
    Source/PluginProcessor.h
    Source/PluginProcessor.cpp
    Source/PluginEditor.h
    Source/PluginEditor.cpp
)

target_compile_definitions(DaftGrunge PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

juce_add_binary_data(DaftGrunge_UI_Assets
    NAMESPACE BinaryData
    SOURCES
        "${CMAKE_CURRENT_SOURCE_DIR}/Assets/background.png"
)

target_link_libraries(DaftGrunge PRIVATE
    DaftGrunge_UI_Assets
    juce::juce_audio_utils
    juce::juce_dsp
)

target_include_directories(DaftGrunge PRIVATE
    "$<TARGET_PROPERTY:DaftGrunge_UI_Assets,INTERFACE_INCLUDE_DIRECTORIES>"
)
