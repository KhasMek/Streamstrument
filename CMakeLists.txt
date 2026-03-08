cmake_minimum_required(VERSION 3.22)
project(Streamstrument VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    minimp3
    GIT_REPOSITORY https://github.com/lieff/minimp3.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    rubberband
    GIT_REPOSITORY https://github.com/breakfastquay/rubberband.git
    GIT_TAG v4.0.0
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    faad2
    GIT_REPOSITORY https://github.com/knik0/faad2.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    stb
    GIT_REPOSITORY https://github.com/nothings/stb.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

set(FAAD_BUNDLED_MODE ON)
FetchContent_MakeAvailable(JUCE minimp3 rubberband faad2 stb)

juce_add_plugin(Streamstrument
    COMPANY_NAME "KhasMek"
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Khas
    PLUGIN_CODE Strm
    FORMATS AU VST3 AUv3 Standalone
    PRODUCT_NAME "Streamstrument"
)

target_sources(Streamstrument
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/LoopCaptureBuffer.cpp
        Source/RadioStream/AudioRingBuffer.cpp
        Source/RadioStream/StreamDecoder.cpp
        Source/RadioStream/Mp3Decoder.cpp
        Source/RadioStream/AacDecoder.cpp
        Source/RadioStream/OggDecoder.cpp
        Source/RadioStream/SampleRateConverter.cpp
        Source/RadioStream/NetworkTransport.cpp
        Source/RadioStream/RadioStreamManager.cpp
        ${rubberband_SOURCE_DIR}/single/RubberBandSingle.cpp
)

target_include_directories(Streamstrument
    PRIVATE
        Source
    SYSTEM PRIVATE
        ${minimp3_SOURCE_DIR}
        ${rubberband_SOURCE_DIR}
        ${faad2_SOURCE_DIR}/include
        ${stb_SOURCE_DIR}
)

target_compile_definitions(Streamstrument
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        MINIMP3_FLOAT_OUTPUT
    PRIVATE
        USE_BQRESAMPLER
        NO_TIMING
        NO_THREADING
        NO_THREAD_CHECKS
)

if (APPLE)
    target_compile_definitions(Streamstrument PRIVATE HAVE_VDSP)
else()
    target_compile_definitions(Streamstrument PRIVATE USE_BUILTIN_FFT)
endif()

if (WIN32)
    target_compile_definitions(Streamstrument PRIVATE NOMINMAX)
endif()

target_link_libraries(Streamstrument
    PRIVATE
        juce::juce_audio_utils
        juce::juce_audio_processors
        juce::juce_dsp
        faad
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)

if (APPLE)
    target_link_libraries(Streamstrument PRIVATE "-framework Accelerate")
endif()
