#pragma once
#include <JuceHeader.h>
#include "Presets.h"
struct Voice : juce::SynthesiserVoice {
 bool canPlaySound(juce::SynthesiserSound*) override { return true; }
 void startNote(int n,float v,juce::SynthesiserSound*,int) override;
 void stopNote(float,bool allowTail) override { if(allowTail) adsr.noteOff(); else { adsr.reset(); clearCurrentNote(); } }
 void pitchWheelMoved(int) override {} void controllerMoved(int,int) override {}
 void renderNextBlock(juce::AudioBuffer<float>&,int,int) override;
 double freq=440,phase=0,phase2=0,sampleRate=44100; float level=0; int note=60,age=0;
 juce::ADSR adsr; const Preset* preset=nullptr; juce::Random rng;
};
struct Sound : juce::SynthesiserSound { bool appliesToNote(int) override{return true;} bool appliesToChannel(int) override{return true;} };
class Processor : public juce::AudioProcessor {
public:
 Processor(); void prepareToPlay(double,int) override; void releaseResources() override {}
 bool isBusesLayoutSupported(const BusesLayout&) const override;
 void processBlock(juce::AudioBuffer<float>&,juce::MidiBuffer&) override;
 juce::AudioProcessorEditor* createEditor() override; bool hasEditor() const override{return true;}
 const juce::String getName() const override{return "JREEMZ BY ZK";}
 bool acceptsMidi() const override{return true;} bool producesMidi() const override{return false;}
 double getTailLengthSeconds() const override{return 4.0;}
 int getNumPrograms() override{return 100;} int getCurrentProgram() override{return current;}
 void setCurrentProgram(int i) override{loadPreset(i);} const juce::String getProgramName(int i) override{return kPresets[juce::jlimit(0,99,i)].name;}
 void changeProgramName(int,const juce::String&) override{}
 void getStateInformation(juce::MemoryBlock&) override; void setStateInformation(const void*,int) override;
 void loadPreset(int i); int current=0;
 juce::AudioProcessorValueTreeState apvts;
private:
 juce::Synthesiser synth; juce::dsp::StateVariableTPTFilter<float> filter;
 juce::dsp::DelayLine<float> delayL{44100*2},delayR{44100*2}; juce::Reverb reverb;
 JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(Processor)
};
