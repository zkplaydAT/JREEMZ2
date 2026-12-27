#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
class Editor : public juce::AudioProcessorEditor, private juce::Timer {
public: explicit Editor(Processor&); void paint(juce::Graphics&) override; void resized() override;
private: void timerCallback() override { repaint(); }
 Processor& proc; juce::Image bg;
 juce::OwnedArray<juce::TextButton> grid;
 struct Knob{ juce::Slider s; std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> at; };
 std::vector<std::unique_ptr<Knob>> knobs;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Editor)
};
