cmake_minimum_required(VERSION 3.22)

project(VocalFit VERSION 0.1.0 LANGUAGES C CXX)

# Configure JUCE_DIR to the JUCE CMake package and JUCE_AAX_SDK_PATH to an
# Avid AAX SDK installation. The SDK is intentionally not vendored here.
set(JUCE_SOURCE_DIR "" CACHE PATH "Optional path to a JUCE source checkout")
if(JUCE_SOURCE_DIR)
    add_subdirectory("${JUCE_SOURCE_DIR}" JUCE)
else()
    find_package(JUCE CONFIG REQUIRED)
endif()

set(JUCE_AAX_SDK_PATH "" CACHE PATH "Path to the licensed Avid AAX SDK")
if(NOT JUCE_AAX_SDK_PATH)
    message(FATAL_ERROR
        "AAX SDK not configured. Set -DJUCE_AAX_SDK_PATH=/path/to/SDK "
        "after obtaining the Avid AAX SDK under its developer terms.")
endif()

juce_set_aax_sdk_path("${JUCE_AAX_SDK_PATH}")

juce_add_plugin(VocalFit
    COMPANY_NAME "272MusicRecords"
    BUNDLE_ID "com.272musicrecords.vocalfit"
    PLUGIN_MANUFACTURER_CODE Tmrf
    PLUGIN_CODE vcFt
    PRODUCT_NAME "272MusicRecords VOCAL FIT"
    DESCRIPTION "Vocal and instrumental interaction processor"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    FORMATS AAX
    AAX_CATEGORY Effect
    AAX_IDENTIFIER "com.272musicrecords.vocalfit"
    VERSION "0.1.0"
)

target_sources(VocalFit PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_features(VocalFit PRIVATE cxx_std_17)

target_compile_definitions(VocalFit
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(VocalFit
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
