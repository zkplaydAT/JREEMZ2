#include "PluginProcessor.h"
#include "PluginEditor.h"
static juce::AudioProcessorValueTreeState::ParameterLayout layout(){
 using P=juce::AudioParameterFloat; std::vector<std::unique_ptr<juce::RangedAudioParameter>> v;
 auto add=[&](auto id,auto name,float lo,float hi,float def){v.push_back(std::make_unique<P>(juce::ParameterID{id,1},name,juce::NormalisableRange<float>(lo,hi,0.001f,0.4f),def));};
 add("attack","Attack",0.001f,2.f,0.01f); add("decay","Decay",0.01f,2.f,0.3f); add("sustain","Sustain",0.f,1.f,0.7f);
 add("release","Release",0.01f,4.f,0.8f); add("cutoff","Filter",80.f,12000.f,4000.f); add("pan","Pan",-1.f,1.f,0.f);
 add("volume","Volume",0.f,1.2f,0.8f); add("glitch","Glitch",0.f,1.f,0.2f); add("space","Space",0.f,1.f,0.5f);
 return {v.begin(),v.end()};
}
Processor::Processor():AudioProcessor(BusesProperties().withOutput("Output",juce::AudioChannelSet::stereo(),true)),apvts(*this,nullptr,"PARAMS",layout()){
 synth.addSound(new Sound()); for(int i=0;i<24;++i) synth.addVoice(new Voice()); loadPreset(0);
}
void Processor::loadPreset(int i){ current=juce::jlimit(0,99,i); auto&p=kPresets[current];
 auto set=[&](const char*id,float x){ if(auto*par=apvts.getParameter(id)) par->setValueNotifyingHost(par->convertTo0to1(x)); };
 set("attack",p.a);set("decay",p.d);set("sustain",p.s);set("release",p.r);set("cutoff",p.cutoff);set("glitch",p.glitch);set("space",p.space);
 for(int v=0;v<synth.getNumVoices();++v) if(auto*voice=dynamic_cast<Voice*>(synth.getVoice(v))) voice->preset=&p;
}
bool Processor::isBusesLayoutSupported(const BusesLayout&l) const { return l.getMainOutputChannelSet()==juce::AudioChannelSet::stereo()||l.getMainOutputChannelSet()==juce::AudioChannelSet::mono(); }
void Processor::prepareToPlay(double sr,int bs){ synth.setCurrentPlaybackSampleRate(sr);
 juce::dsp::ProcessSpec spec{sr,(juce::uint32)bs,2}; filter.prepare(spec); filter.setType(juce::dsp::StateVariableTPTFilterType::lowpass);
 delayL.prepare(spec);delayR.prepare(spec); reverb.setSampleRate(sr);
 for(int v=0;v<synth.getNumVoices();++v) if(auto*voice=dynamic_cast<Voice*>(synth.getVoice(v))) voice->sampleRate=sr;
}
void Voice::startNote(int n,float v,juce::SynthesiserSound*,int){ note=n;level=v;age=0;phase=phase2=0;
 freq=juce::MidiMessage::getMidiNoteInHertz(n); juce::ADSR::Parameters ap{0.01f,0.3f,0.7f,0.8f};
 if(preset) ap={preset->a,preset->d,preset->s,preset->r}; adsr.setSampleRate(sampleRate); adsr.setParameters(ap); adsr.noteOn(); }
void Voice::renderNextBlock(juce::AudioBuffer<float>&b,int start,int num){
 float det=preset?preset->detune:0.f; int wave=preset?preset->wave:0; float gl=preset?preset->glitch:0.f;
 double f2=freq*std::pow(2.0,(det+7.0)/1200.0);
 for(int i=0;i<num;++i){ if(!adsr.isActive()){clearCurrentNote();break;}
  auto osc=[&](double ph){ double t=ph/juce::MathConstants<double>::twoPi; t-=std::floor(t);
   return wave==0?std::sin(ph):wave==1?(2*std::abs(2*t-1)-1):wave==2?(2*t-1):(t<0.5?0.7:-0.7); };
  float x=(float)(0.65*osc(phase)+0.35*osc(phase2))*level*adsr.getNextSample()*0.22f;
  if(gl>0.05f && (age%2048)<(int)(gl*300)) x=std::round(x*8.f)/8.f; // bit-crush glitch gate
  phase+=juce::MathConstants<double>::twoPi*freq/sampleRate; phase2+=juce::MathConstants<double>::twoPi*f2/sampleRate; ++age;
  for(int c=0;c<b.getNumChannels();++c) b.addSample(c,start+i,x); }
}
void Processor::processBlock(juce::AudioBuffer<float>&b,juce::MidiBuffer&midi){
 juce::ScopedNoDenormals noDenormals; b.clear(); synth.renderNextBlock(b,midi,0,b.getNumSamples());
 filter.setCutoffFrequency(apvts.getRawParameterValue("cutoff")->load());
 juce::dsp::AudioBlock<float> block(b); juce::dsp::ProcessContextReplacing<float> ctx(block); filter.process(ctx);
 float space=apvts.getRawParameterValue("space")->load(), pan=apvts.getRawParameterValue("pan")->load(), vol=apvts.getRawParameterValue("volume")->load();
 juce::Reverb::Parameters rp; rp.roomSize=0.4f+space*0.55f; rp.wetLevel=space*0.45f; rp.dryLevel=0.85f; rp.damping=0.35f; reverb.setParameters(rp);
 if(b.getNumChannels()>=2){ reverb.processStereo(b.getWritePointer(0),b.getWritePointer(1),b.getNumSamples());
  float lg=vol*std::sqrt(0.5f*(1.f-pan)), rg=vol*std::sqrt(0.5f*(1.f+pan));
  b.applyGain(0,0,b.getNumSamples(),lg*1.414f); b.applyGain(1,0,b.getNumSamples(),rg*1.414f); }
 else b.applyGain(vol);
}
juce::AudioProcessorEditor* Processor::createEditor(){ return new Editor(*this); }
void Processor::getStateInformation(juce::MemoryBlock&d){ auto s=apvts.copyState(); s.setProperty("preset",current,nullptr); juce::MemoryOutputStream o(d,true); s.writeToStream(o); }
void Processor::setStateInformation(const void*data,int size){ auto s=juce::ValueTree::readFromStream(juce::MemoryInputStream(data,(size_t)size,false)); if(s.isValid()){apvts.replaceState(s); loadPreset((int)s.getProperty("preset",0));} }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){ return new Processor(); }
