cmake_minimum_required(VERSION 3.22)
project(G3XDrive VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
option(G3X_BUILD_PLUGIN "Build JUCE plugin" ON)
option(G3X_BUILD_TESTS "Build DSP tests" ON)
add_library(G3XDriveDSP STATIC src/Engine.cpp)
target_include_directories(G3XDriveDSP PUBLIC src)
set_target_properties(G3XDriveDSP PROPERTIES CXX_VISIBILITY_PRESET hidden)
if(MSVC)
  target_compile_options(G3XDriveDSP PRIVATE /W4 /permissive-)
else()
  target_compile_options(G3XDriveDSP PRIVATE -Wall -Wextra -Wpedantic)
endif()
if(G3X_BUILD_PLUGIN)
  include(FetchContent)
  FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.1 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(JUCE)
  juce_add_plugin(G3XDrive COMPANY_NAME "G3X Audio"
    BUNDLE_ID "com.g3xaudio.drive"
    PLUGIN_MANUFACTURER_CODE G3Xa PLUGIN_CODE Drve
    FORMATS VST3 Standalone PRODUCT_NAME "G3X Drive"
    IS_SYNTH FALSE NEEDS_MIDI_INPUT FALSE NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE COPY_PLUGIN_AFTER_BUILD FALSE)
  target_sources(G3XDrive PRIVATE src/PluginProcessor.cpp src/PluginProcessor.hpp src/PluginEditor.cpp src/PluginEditor.hpp)
  target_include_directories(G3XDrive PRIVATE src)
  target_compile_definitions(G3XDrive PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
  target_link_libraries(G3XDrive PRIVATE G3XDriveDSP juce::juce_audio_utils)
endif()
if(G3X_BUILD_TESTS)
  enable_testing()
  add_executable(G3XDriveTests tests/EngineTests.cpp)
  target_link_libraries(G3XDriveTests PRIVATE G3XDriveDSP)
  add_test(NAME G3XDriveDSP COMMAND G3XDriveTests)
endif()
