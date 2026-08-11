/*
 *  PluginEditor.cpp
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "PluginEditor.h"
#include "PluginProcessor.h"

NylonAudioProcessorEditor::NylonAudioProcessorEditor (NylonAudioProcessor& p)
    : AudioProcessorEditor (&p),
      processor (p),
      uiTimer (wcas::uiUpdateFrequency),
#if defined(NYLON_LAYOUT_DEV) && NYLON_LAYOUT_DEV
      layoutReader (layoutFile, true)
#else
      layoutReader ({}, false)
#endif
{
    setResizable (false, false);

    setWantsKeyboardFocus (true);
    layoutReader.addListener (this);
    setSize (1, 1);

    try
    {
        int size = 0;
        Json newLayout = Json::parse (BinaryData::getNamedResource ("Layout_json", size));
        layoutReader.setBinaryLayout (newLayout);
    } catch (std::exception const&)
    {
        DBG ("Error reading layout file");
    }

    layoutReader.parseLayout();
}

NylonAudioProcessorEditor::~NylonAudioProcessorEditor()
{
    setScopeTarget (nullptr);
    this->setLookAndFeel (nullptr);
}

void NylonAudioProcessorEditor::paint (Graphics& g)
{
}

void NylonAudioProcessorEditor::initializeComponents()
{
    auto& p = processor;

    // connect undo button with statemanager
    UndoController::Components ud {};
    ud.undo = layout->find<wcas::Button> ("undo");
    ud.redo = layout->find<wcas::Button> ("redo");
    undoController = std::make_unique<UndoController> (ud, p.stateManager);

    // connect reset button to bezier view
    BezierController::Components bc {};
    bc.aReset = layout->find<wcas::Button> ("a_reset_button");
    bc.aView = layout->find<wcas::BezierView> ("a_bezier_view");
    bc.bReset = layout->find<wcas::Button> ("b_reset_button");
    bc.bView = layout->find<wcas::BezierView> ("b_bezier_view");
    bezierController = std::make_unique<BezierController> (bc);

    // initialize save form and save buttons in header
    SaveController::Components sc {};
    sc.resaveHeaderBtn = layout->find<wcas::Button> ("resave");
    sc.saveHeaderBtn = layout->find<wcas::Button> ("save");
    sc.dialog = layout->find<wcas::Base> ("saveDialog");
    sc.saveBtn = layout->find<wcas::Button> ("saveDialog_save");
    saveController = std::make_unique<SaveController> (sc, p.presetManager);
    saveController->linkUiState (p.uiStateManager.getState());

    // initialize preset management
    PresetController::Components pc {};
    pc.selector = layout->find<wcas::Button> ("preset_selector");
    pc.synth = layout->find<wcas::Base> ("uiSynth");
    pc.browser = layout->find<wcas::Base> ("uiPresetBrowser");
    pc.close = layout->find<wcas::Button> ("closePresetBrowser");
    pc.search = layout->find<wcas::Textfield> ("presetSearch");
    pc.viewer = layout->find<Viewer> ("presetViewer");
    pc.reset = layout->find<wcas::Button> ("default");
    pc.previous = layout->find<wcas::Button> ("prevPreset");
    pc.next = layout->find<wcas::Button> ("nextPreset");
    presetController = std::make_unique<PresetController> (pc, p.presetManager, uiTimer);
    presetController->linkUiState (p.uiStateManager.getState());

    scope = layout->find<wcas::TriggeredScope> ("oscilloscope_view");

    ZoomController::Components zc {};
    zc.less = layout->find<wcas::Button> ("zoomLess");
    zc.more = layout->find<wcas::Button> ("zoomMore");
    zc.factor = layout->find<wcas::Label> ("zoomFactor");
    zoomController = std::make_unique<ZoomController> (zc, p.globalSettings, *this, *layout);
    zoomController->linkUiState (p.uiStateManager.getState());
}

void NylonAudioProcessorEditor::resized()
{
}

void NylonAudioProcessorEditor::layoutChanged (Json newLayout)
{
    // first, clear everything.
    setScopeTarget (nullptr);
    removeAllChildren();
    this->setLookAndFeel (nullptr);
    this->scope = nullptr;
    layout.reset();
    setSize (1, 1);

    // create new layout.
    wcas::AppBuilder builder (uiTimer, newLayout);
    layout.reset (builder.getLayout());
    initializeComponents();

    // link audio and ui state
    layout->linkParameters (processor.stateManager.getParameterVector());
    layout->linkUiState (processor.uiStateManager.getState());

    // initialize ui
    addAndMakeVisible (layout.get());
    setLookAndFeel (&lookAndFeel);

    layout->setSize (1024, 720);
    zoomController->rescale();

    setScopeTarget (scope);

    repaint();
}

void NylonAudioProcessorEditor::fillScope (const AudioBuffer<float>& buffer)
{
    if (scope)
        scope->addSamples (buffer);
}

void NylonAudioProcessorEditor::setScopeTarget (wcas::TriggeredScope* newScope)
{
    processor.setScopeTarget (newScope);
}

wcas::LayoutReader* NylonAudioProcessorEditor::getLayoutReader()
{
    return &layoutReader;
}

void NylonAudioProcessorEditor::visibilityChanged()
{
    if (zoomController)
        zoomController->rescale();
}
