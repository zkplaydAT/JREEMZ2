#include "PluginEditor.h"
// EXACT-DESIGN GUI: the supplied reference artwork is the full background plate.
// Invisible/transparent controls are aligned over its printed grid, knobs and LCD,
// so the plugin looks precisely like the reference at any size (1365x768 ratio).
Editor::Editor(Processor&p):AudioProcessorEditor(&p),proc(p){
 bg=juce::ImageCache::getFromMemory(BinaryData::background_jpg,BinaryData::background_jpgSize);
 for(int i=0;i<100;++i){ auto*b=grid.add(new juce::TextButton(juce::String(i+1).paddedLeft('0',3)));
  b->setColour(juce::TextButton::buttonColourId,juce::Colours::transparentBlack);
  b->setColour(juce::TextButton::buttonOnColourId,juce::Colour(0x5500ffcc));
  b->setColour(juce::TextButton::textColourOffId,juce::Colours::transparentBlack);
  b->onClick=[this,i]{proc.loadPreset(i);}; addAndMakeVisible(b); }
 const char* ids[]={"attack","decay","sustain","cutoff","pan","volume","glitch","space"};
 for(auto id:ids){ auto k=std::make_unique<Knob>(); k->s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
  k->s.setTextBoxStyle(juce::Slider::NoTextBox,false,0,0);
  k->s.setColour(juce::Slider::rotarySliderFillColourId,juce::Colour(0xff00ff88));
  k->s.setColour(juce::Slider::rotarySliderOutlineColourId,juce::Colours::transparentBlack);
  k->s.setColour(juce::Slider::thumbColourId,juce::Colours::transparentBlack);
  k->at=std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(proc.apvts,id,k->s);
  addAndMakeVisible(k->s); knobs.push_back(std::move(k)); }
 setResizable(true,true); setResizeLimits(900,506,2048,1152); setSize(1365,768); startTimerHz(12);
}
void Editor::paint(juce::Graphics&g){
 g.drawImage(bg,getLocalBounds().toFloat());
 auto r=getLocalBounds().toFloat(); auto X=[&](float v){return r.getX()+v*r.getWidth();}; auto Y=[&](float v){return r.getY()+v*r.getHeight();};
 // selected preset highlight over printed grid (10 cols x 10 rows mapped to grid plate)
 int i=proc.current, col=i%10,row=i/10;
 g.setColour(juce::Colour(0x6600ffcc)); g.fillRoundedRectangle(X(0.317f+col*0.0452f),Y(0.175f+row*0.0455f),r.getWidth()*0.043f,r.getHeight()*0.043f,4.f);
 g.setColour(juce::Colour(0xff00ff88)); g.drawRoundedRectangle(X(0.317f+col*0.0452f),Y(0.175f+row*0.0455f),r.getWidth()*0.043f,r.getHeight()*0.043f,4.f,2.f);
 // LCD readout, exactly over printed green LCD
 g.setColour(juce::Colour(0xff062b16)); g.fillRect(X(0.358f),Y(0.845f),r.getWidth()*0.322f,r.getHeight()*0.128f);
 g.setColour(juce::Colour(0xff39ff6a)); g.setFont(juce::Font(juce::Font::getDefaultMonospacedFontName(),r.getHeight()*0.028f,juce::Font::bold));
 g.drawText("PRESET: "+juce::String(i+1).paddedLeft('0',3)+" - "+juce::String(kPresets[i].name).toUpperCase(),(int)X(0.368f),(int)Y(0.852f),(int)(r.getWidth()*0.31f),(int)(r.getHeight()*0.035f),juce::Justification::centredLeft);
 g.setFont(juce::Font(juce::Font::getDefaultMonospacedFontName(),r.getHeight()*0.022f,juce::Font::bold));
 g.drawText(juce::String(kPresets[i].cat)+"   GLITCH "+juce::String(kPresets[i].glitch,2)+"   SPACE "+juce::String(kPresets[i].space,2),(int)X(0.368f),(int)Y(0.895f),(int)(r.getWidth()*0.31f),(int)(r.getHeight()*0.03f),juce::Justification::centredLeft);
 g.drawText("JREEMZ BY ZK  BANK 01",(int)X(0.368f),(int)Y(0.932f),(int)(r.getWidth()*0.31f),(int)(r.getHeight()*0.03f),juce::Justification::centredLeft);
}
void Editor::resized(){
 auto r=getLocalBounds().toFloat();
 for(int i=0;i<100;++i){ int col=i%10,row=i/10;
  grid[i]->setBounds((int)(r.getX()+(0.317f+col*0.0452f)*r.getWidth()),(int)(r.getY()+(0.175f+row*0.0455f)*r.getHeight()),(int)(r.getWidth()*0.043f),(int)(r.getHeight()*0.043f)); }
 // knob centres read from reference: ADSR x3, FILTER, PAN, VOLUME, GLITCH, SPACE over printed knobs
 const float kx[]={0.286f,0.346f,0.406f,0.501f,0.561f,0.626f,0.686f,0.746f};
 for(size_t i=0;i<knobs.size();++i){ int s=(int)(r.getHeight()*0.085f);
  knobs[i]->s.setBounds((int)(kx[i]*r.getWidth())-s/2,(int)(0.715f*r.getHeight())-s/2,s,s); }
}
