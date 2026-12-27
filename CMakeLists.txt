cmake_minimum_required(VERSION 3.22)
project(JREEMZ_BY_ZK VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)
# Point JUCE_DIR to a JUCE 8 checkout, or place JUCE in ./JUCE
if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/JUCE/CMakeLists.txt)
  add_subdirectory(JUCE)
else()
  find_package(JUCE CONFIG REQUIRED)
endif()
juce_add_plugin(JreemzByZK
  COMPANY_NAME "ZK" PLUGIN_MANUFACTURER_CODE Zkzk PLUGIN_CODE Jrmz
  FORMATS VST3 AU Standalone
  PRODUCT_NAME "JREEMZ BY ZK" IS_SYNTH TRUE NEEDS_MIDI_INPUT TRUE NEEDS_MIDI_OUTPUT FALSE IS_MIDI_EFFECT FALSE)
juce_generate_juce_header(JreemzByZK)
juce_add_binary_data(JreemzAssets SOURCES Assets/background.jpg)
target_sources(JreemzByZK PRIVATE Source/PluginProcessor.cpp Source/PluginEditor.cpp)
target_compile_definitions(JreemzByZK PUBLIC JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0)
target_link_libraries(JreemzByZK PRIVATE JreemzAssets juce::juce_audio_utils juce::juce_dsp PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags juce::juce_recommended_warning_flags)
