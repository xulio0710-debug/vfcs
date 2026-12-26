#pragma once
#include "PluginProcessor.h"
#include "GUI/VFCSComponents.h"

// Todo se dibuja en las coordenadas de la imagen aprobada (1274 x 1234) y se escala.
class VFCSCanvas : public juce::Component, private juce::Timer
{
public:
    static constexpr int width = 1274, height = 1234;
    explicit VFCSCanvas (VFCSProcessor&);
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override;
    VFCSProcessor& processor;
    juce::OwnedArray<juce::Component> controls;
    juce::TextButton capture { "CAPTURE" }, playWord { "PLAY WORD" }, preview { "PREVIEW" }, drag { "DRAG TO DAW" };
    double shownBpm = 0.0;
    int shownNum = 0, shownDen = 0;
};

class VFCSEditor : public juce::AudioProcessorEditor
{
public:
    explicit VFCSEditor (VFCSProcessor&);
    ~VFCSEditor() override;
    void resized() override;
private:
    vfcs::LookAndFeel lookAndFeel;
    VFCSCanvas canvas;
    juce::TooltipWindow tooltips { this };
};
