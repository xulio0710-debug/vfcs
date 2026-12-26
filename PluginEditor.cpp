#include "PluginEditor.h"

using namespace vfcs;

VFCSCanvas::VFCSCanvas (VFCSProcessor& p) : processor (p)
{
    auto& s = p.apvts;
    auto add = [this] (juce::Component* c, int x, int y, int w, int h)
    { controls.add (c); addAndMakeVisible (c); c->setBounds (x, y, w, h); };
    auto knob = [&] (const char* id, const char* title, int cx, int y)
    { add (new Knob (s, id, title), cx - 57, y, 114, 134); };

    knob ("stutterRepeats", "REPEATS", 153, 541); knob ("stutterRate", "RATE", 276, 541);
    knob ("stutterFade", "FADE IN", 399, 541);    knob ("stutterPan", "PAN", 509, 541);
    knob ("stutterOutput", "OUTPUT", 617, 541);
    add (new Toggle (s, "stutterOn"), 616, 506, 52, 26);

    knob ("tapeTime", "TIME", 778, 541); knob ("tapeSpeed", "SPEED", 901, 541);
    knob ("tapeMix", "MIX", 1154, 541);
    add (new Knob (s, "tapeCurve", "CURVE", false), 968, 541, 114, 134);
    add (new Selector (s, "tapeCurve"), 966, 651, 130, 30);
    add (new Toggle (s, "tapeOn"), 1155, 506, 52, 26);

    knob ("distDrive", "DRIVE", 146, 750); knob ("distTone", "TONE", 283, 750);
    knob ("distMix", "MIX", 419, 750);
    add (new Selector (s, "distMode"), 503, 809, 132, 40);
    add (new Toggle (s, "distOn"), 580, 719, 52, 26);

    knob ("phoneLowCut", "LOW CUT", 756, 750); knob ("phoneHighCut", "HIGH CUT", 890, 750);
    knob ("phoneReso", "RESONANCE", 1017, 750); knob ("phoneMix", "MIX", 1152, 750);
    add (new Toggle (s, "phoneOn"), 1154, 718, 52, 26);

    add (new AlgorithmBar (s, "modAlgo"), 97, 950, 548, 36);
    knob ("modRate", "RATE", 154, 985); knob ("modDepth", "DEPTH", 291, 985);
    knob ("modWidth", "WIDTH", 435, 985); knob ("modMix", "MIX", 576, 985);
    add (new Toggle (s, "modOn"), 588, 920, 52, 26);

    knob ("verbSize", "SIZE", 760, 962); knob ("verbDecay", "DECAY", 893, 962);
    knob ("verbTone", "TONE", 1024, 962); knob ("verbMix", "MIX", 1153, 962);
    add (new Toggle (s, "verbOn"), 1154, 920, 52, 26);

    // Sin motor todavía: visibles pero desactivados, para no fingir funciones.
    juce::TextButton* buttons[] = { &capture, &playWord, &preview, &drag };
    const int xs[] = { 60, 362, 650, 938 }, ws[] = { 278, 266, 265, 275 };
    for (int i = 0; i < 4; ++i)
    {
        buttons[i]->setBounds (xs[i], 417, ws[i], 60);
        buttons[i]->setEnabled (false);
        buttons[i]->setTooltip (i == 0 ? "Disponible en el Milestone 02" : i == 3 ? "Disponible en el Milestone 09"
                                                                                  : "Disponible en el Milestone 03");
        buttons[i]->setAlpha (0.55f); // atenuado hasta que funcione
        addAndMakeVisible (buttons[i]);
    }
    capture.getProperties().set ("primary", true);
    setSize (width, height);
    startTimerHz (10);
}

void VFCSCanvas::timerCallback()
{
    if (! juce::approximatelyEqual (processor.hostBpm.load(), shownBpm)
        || processor.sigNum.load() != shownNum || processor.sigDen.load() != shownDen)
        repaint (800, 40, 320, 100);
}

void VFCSCanvas::paint (juce::Graphics& g)
{
    g.fillAll (colours::background);
    drawGlowPanel (g, { 24.0f, 18.0f, 1228.0f, 1184.0f }, 46.0f, 0.8f);

    auto text = [&g] (const juce::String& t, int x, int y, int w, int h, float size,
                      juce::Justification j = juce::Justification::centred)
    { g.setFont (font (size)); g.drawText (t, x, y, w, h, j); };

    // Logo
    g.setColour (colours::cyan);
    const float bars[] = { 28, 56, 92, 66, 42, 18 };
    for (int i = 0; i < 6; ++i)
        g.fillRoundedRectangle (108.0f + 17.0f * (float) i, 94.0f - bars[i] * 0.5f, 10.0f, bars[i], 5.0f);
    g.setFont (font (82.0f).italicised());
    g.drawText ("VFCS", 246, 40, 300, 80, juce::Justification::centredLeft);
    g.setColour (colours::text);
    g.setFont (font (22.0f, false).italicised());
    g.drawText ("by Prod Gebe", 340, 108, 170, 26, juce::Justification::centredRight);

    // BPM y compás leídos del host
    shownBpm = processor.hostBpm.load(); shownNum = processor.sigNum.load(); shownDen = processor.sigDen.load();
    drawGlowPanel (g, { 806.0f, 68.0f, 130.0f, 44.0f }, 9.0f);
    drawGlowPanel (g, { 975.0f, 68.0f, 132.0f, 44.0f }, 9.0f);
    g.setColour (colours::text);
    text ("BPM", 806, 42, 130, 24, 17.0f);       text (juce::String (juce::roundToInt (shownBpm)), 806, 68, 130, 44, 28.0f);
    text ("HOST SYNC", 806, 114, 130, 20, 13.0f);
    text ("TIME SIG", 975, 42, 132, 24, 17.0f);  text (juce::String (shownNum) + "/" + juce::String (shownDen), 975, 68, 132, 44, 28.0f);
    text ("QUANTIZE", 975, 114, 132, 20, 13.0f);

    // Ajustes: engranaje atenuado hasta el Milestone 10
    juce::Path gear;
    gear.addStar ({ 1177.0f, 89.0f }, 8, 18.0f, 24.0f, 0.2f);
    gear.addEllipse (1168.0f, 80.0f, 18.0f, 18.0f);
    gear.setUsingNonZeroWinding (false);
    g.setColour (colours::text.withAlpha (0.55f));
    g.fillPath (gear);

    // Origen y forma de onda (vacía hasta la captura)
    text ("SOURCE", 86, 152, 100, 30, 20.0f, juce::Justification::centredLeft);
    drawGlowPanel (g, { 202.0f, 147.0f, 354.0f, 38.0f }, 19.0f);
    g.setColour (colours::text);
    text (juce::String::fromUTF8 ("Sin captura"), 222, 147, 300, 38, 17.0f, juce::Justification::centredLeft);
    drawGlowPanel (g, { 61.0f, 196.0f, 1155.0f, 203.0f }, 22.0f, 0.35f);
    g.setColour (colours::cyan.withAlpha (0.4f));
    g.drawHorizontalLine (298, 72.0f, 1204.0f);

    const juce::Rectangle<float> panels[] = { { 61, 494, 627, 196 }, { 706, 495, 517, 196 },
        { 62, 707, 595, 185 }, { 678, 709, 545, 183 }, { 63, 911, 596, 210 }, { 679, 911, 546, 210 } };
    const char* names[] = { "STUTTER", "TAPE STOP", "DISTORTION", "PHONE", "MODULATION", "BACKVERB" };
    for (int i = 0; i < 6; ++i)
    {
        drawGlowPanel (g, panels[i], 20.0f);
        g.setColour (colours::text);
        text (names[i], (int) panels[i].getX() + 25, (int) panels[i].getY() + 7, 220, 28, 24.0f, juce::Justification::centredLeft);
    }
    text ("MODE", 503, 778, 132, 24, 17.0f);

    text ("v1.0.0", 64, 1160, 100, 26, 16.0f, juce::Justification::centredLeft);
    text ("AUDIO MOVES DIFFERENT HERE.", 390, 1158, 500, 28, 19.0f);
    text (juce::String::fromUTF8 ("WINDOWS \xe2\x80\xa2 VST3"), 1010, 1160, 200, 26, 16.0f, juce::Justification::centredRight);
}

VFCSEditor::VFCSEditor (VFCSProcessor& p) : AudioProcessorEditor (p), canvas (p)
{
    setLookAndFeel (&lookAndFeel);
    addAndMakeVisible (canvas);
    canvas.sendLookAndFeelChange();
    setResizable (true, true);
    setResizeLimits (637, 617, VFCSCanvas::width, VFCSCanvas::height);
    getConstrainer()->setFixedAspectRatio ((double) VFCSCanvas::width / VFCSCanvas::height);
    setSize (892, 864);
}

VFCSEditor::~VFCSEditor() { setLookAndFeel (nullptr); }

void VFCSEditor::resized()
{
    canvas.setTransform (juce::AffineTransform::scale ((float) getWidth() / VFCSCanvas::width));
}
