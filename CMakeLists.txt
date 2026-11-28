cmake_minimum_required(VERSION 3.22)
project(G3XTempoDelay VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(G3X_BUILD_PLUGIN "Build JUCE plugin" ON)
option(G3X_BUILD_TESTS "Build DSP tests" ON)
add_library(G3XTempoDelayDSP STATIC src/Engine.cpp)
target_include_directories(G3XTempoDelayDSP PUBLIC src)
set_target_properties(G3XTempoDelayDSP PROPERTIES CXX_VISIBILITY_PRESET hidden)
if(MSVC)
  target_compile_options(G3XTempoDelayDSP PRIVATE /W4 /permissive-)
else()
  target_compile_options(G3XTempoDelayDSP PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(G3X_BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.1 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
  juce_add_plugin(G3XTempoDelay COMPANY_NAME "G3X Audio"
    BUNDLE_ID "com.g3xaudio.tempodelay"
    PLUGIN_MANUFACTURER_CODE G3Xa PLUGIN_CODE TDel
    FORMATS VST3 Standalone PRODUCT_NAME "G3X Tempo Delay"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE COPY_PLUGIN_AFTER_BUILD FALSE)
  target_sources(G3XTempoDelay PRIVATE src/PluginProcessor.cpp src/PluginProcessor.hpp src/PluginEditor.cpp src/PluginEditor.hpp)
  target_include_directories(G3XTempoDelay PRIVATE src)
  target_compile_definitions(G3XTempoDelay PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(G3XTempoDelay PRIVATE G3XTempoDelayDSP juce::juce_audio_utils)
endif()
if(G3X_BUILD_TESTS)
  enable_testing()
  add_executable(G3XTempoDelayTests tests/EngineTests.cpp)
  target_link_libraries(G3XTempoDelayTests PRIVATE G3XTempoDelayDSP)
  add_test(NAME G3XTempoDelayDSP COMMAND G3XTempoDelayTests)
endif()
