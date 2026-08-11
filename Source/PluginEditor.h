/*
 *  PluginEditor.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "Nylon.h"
#include "Controller/SaveController.h"
#include "Controller/UndoController.h"
#include "Controller/BezierController.h"
#include "Controller/PresetController.h"
#include "Controller/ZoomController.h"
#include "PresetAdaptor.h"

class NylonAudioProcessor;

class NylonAudioProcessorEditor : public AudioProcessorEditor,
                                  public wcas::LayoutReader::Listener
{
public:
    NylonAudioProcessorEditor (NylonAudioProcessor&);
    ~NylonAudioProcessorEditor() override;
    void paint (Graphics& g) override;
    void resized() override;
    void layoutChanged (Json newLayout) override;
    void fillScope (const AudioBuffer<float>& buffer);
    wcas::LayoutReader* getLayoutReader();
    void visibilityChanged() override;

private:
    void initializeComponents();
    void setScopeTarget (wcas::TriggeredScope* newScope);

private:
#if defined(NYLON_LAYOUT_DEV) && NYLON_LAYOUT_DEV
    #if defined(_MSC_VER)
    const File layoutFile = File::getSpecialLocation (File::SpecialLocationType::currentApplicationFile).getChildFile ("../../../../../../Resources/Layout/Layout.json");
    #else
    const File layoutFile = File::getSpecialLocation (File::SpecialLocationType::currentApplicationFile).getChildFile ("../../../../../Resources/Layout/Layout.json");
    #endif
#else
    const File layoutFile;
#endif

    NylonAudioProcessor& processor;
    wcas::LookAndFeel lookAndFeel;
    std::unique_ptr<wcas::Layout> layout;
    std::unique_ptr<wcas::SaveController> saveController;
    std::unique_ptr<wcas::UndoController> undoController;
    std::unique_ptr<wcas::BezierController> bezierController;
    std::unique_ptr<wcas::PresetController> presetController;
    std::unique_ptr<wcas::ZoomController> zoomController;
    wcas::ObservableTimer uiTimer;
    wcas::LayoutReader layoutReader;
    wcas::TriggeredScope* scope = nullptr;
    Random random;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NylonAudioProcessorEditor)
};
