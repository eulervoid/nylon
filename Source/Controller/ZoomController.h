/*
 *  ZoomController.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "Nylon.h"

namespace wcas
{

    class ZoomController : public UiStateObserver
    {
    public:
        struct Components
        {
            wcas::Button *less, *more;
            wcas::Label* factor;
        };

        ZoomController (Components components, PropertiesFile& globalSettings, Component& editor, Component& layout) : components (components),
                                                                                                                       globalSettings (globalSettings),
                                                                                                                       editor (editor),
                                                                                                                       layout (layout)
        {
            registerUiParameterId ("/preferences/ui/zoom");

            auto* less = components.less;
            auto* more = components.more;

            if (less)
                less->setOnButtonClickFunction ([this]() {
                    addZoomFactor (-10);
                });

            if (more)
                more->setOnButtonClickFunction ([this]() {
                    addZoomFactor (10);
                });
        }

        void addZoomFactor (int delta)
        {
            float value = getValueOf ("/preferences/ui/zoom");
            setDenormalizedParameterFromUi ("/preferences/ui/zoom", value + delta);
        }

        void uiNumberParameterChanged (const juce::String& id, const var& /**/, const var& denormalized, const juce::String& formatted)
        {
            if (id == "/preferences/ui/zoom")
                setScaleFactor (denormalized);
        }

        void setScaleFactor (int scaleInPercent)
        {
            auto scale = scaleInPercent / 100.0f;

            globalSettings.setValue ("uiZoom", scaleInPercent);
            editor.setSize (std::round (1024 * scale), std::round (720 * scale));
            layout.setTransform (AffineTransform::scale (scale));
            editor.repaint();
        }

        void rescale()
        {
            globalSettings.reload();

            auto globalScale = globalSettings.getValue ("uiZoom", "100").getIntValue();
            int localScale = getValueOf ("/preferences/ui/zoom");

            if (globalScale == localScale)
                setScaleFactor (getValueOf ("/preferences/ui/zoom"));
            else
                setDenormalizedParameterFromUi ("/preferences/ui/zoom", globalScale);
        }

    private:
        Components components;
        PropertiesFile& globalSettings;
        Component &editor, &layout;
    };
}
