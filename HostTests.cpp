#include "PluginProcessor.h"
#include <iostream>

static int failures = 0;
static void check (bool ok, const char* name)
{
    std::cout << (ok ? "PASS  " : "FAIL  ") << name << '\n';
    if (! ok) ++failures;
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI gui;
    VFCSProcessor a, b;

    check (a.getParameters().size() == 32, "32 parametros");

    auto* drive = a.apvts.getParameter ("distDrive");
    drive->setValueNotifyingHost (0.8f);
    a.apvts.getParameter ("modAlgo")->setValueNotifyingHost (1.0f);
    juce::MemoryBlock state;
    a.getStateInformation (state);
    b.setStateInformation (state.getData(), (int) state.getSize());
    check (std::abs (b.apvts.getParameter ("distDrive")->getValue() - 0.8f) < 0.001f, "estado: drive restaurado");
    check (b.apvts.getParameter ("modAlgo")->getCurrentValueAsText() == "Doubler", "estado: algoritmo restaurado");

    a.prepareToPlay (48000.0, 512);
    juce::AudioBuffer<float> buffer (2, 512), original;
    juce::Random r (1);
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 512; ++i)
            buffer.setSample (c, i, r.nextFloat() - 0.5f);
    original.makeCopyOf (buffer);
    juce::MidiBuffer midi;
    a.processBlock (buffer, midi);
    bool same = true;
    for (int c = 0; c < 2; ++c)
        for (int i = 0; i < 512; ++i)
            same = same && juce::exactlyEqual (buffer.getSample (c, i), original.getSample (c, i));
    check (same, "audio intacto (passthrough)");

    if (argc > 1) // captura de la interfaz a PNG
    {
        std::unique_ptr<juce::AudioProcessorEditor> ed (a.createEditor());
        drive->setValueNotifyingHost (0.5f);
        a.apvts.getParameter ("modAlgo")->setValueNotifyingHost (1.0f / 3.0f);
        ed->setSize (1274, 1234);
        auto image = ed->createComponentSnapshot (ed->getLocalBounds());
        juce::File file (juce::File::getCurrentWorkingDirectory().getChildFile (argv[1]));
        file.deleteFile();
        juce::FileOutputStream out (file);
        check (out.openedOk() && juce::PNGImageFormat().writeImageToStream (image, out), "captura de interfaz");
    }
    return failures == 0 ? 0 : 1;
}
