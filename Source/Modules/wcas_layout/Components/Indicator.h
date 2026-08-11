/*
 *  Indicator.h
 *  Nylon
 *
 *  Copyright (c) 2019 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Indicator : public Base
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            backgroundColourId = 0x2300000,
            indicatorLowColourId = 0x2300001,
            indicatorHighColourId = 0x2300002,
            limitColourId = 0x2300003,
        };

        enum Mode {
            lamp,
            meter
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        Indicator (Base* base, const String& parameterId, const String& uiParameterId, Mode mode)
            : Base (base),
              mode (mode)
        {
            registerParameter (parameterId);
            registerUiParameterId (uiParameterId);
        }

        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawIndicator (g, *this);
        }

        void uiNumberParameterChanged (const String& uiParameterId, const var& normalized, const var& /**/, const String& /**/) override
        {
            state = normalized;
            repaint();
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
            {
                state = p->getValueModulated();
                repaint();
            }
        }

        float getState()
        {
            return state;
        }

        Mode getMode()
        {
            return mode;
        }

    private:
        float state;
        Mode mode;
    };
}
