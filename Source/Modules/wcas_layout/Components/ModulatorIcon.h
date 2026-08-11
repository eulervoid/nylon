/*
 *  ModulatorIcon.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ModulatorIcon : public Base,
                          public Chooseable
    {
    public:
        /**
         * ColourIds for this component.
         * Use these with juce component methods Component::setColour() and Component::findColour()
         */
        enum ColourIds {
            fontColourId = 0x2100000,
            unfinishedColourId = 0x2100001,
            progressColourId = 0x2100002
        };

        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            thickness = 0x3400000,
            fontSize = 0x3400001
        };

        /**
         * Constructor
         * @param base
         * @param iconFileName The filename to be used for drawing. This is searched for its first DrawablePath and uses that.
         * Keep that in mind when using and designing the vector files.
         */
        ModulatorIcon (Base* base, const String& parameterId, std::vector<String> iconFileNames)
            : Base (base),
              Chooseable (static_cast<int> (iconFileNames.size())),
              progress (.5f)
        {
            registerParameter (parameterId);

            for (const auto& iconFileName : iconFileNames)
            {
                auto path = wcas::getPath (iconFileName);
                if (path.isEmpty())
                    continue;
                icons.push_back (path);
            }

            // Make sure all paths could be loaded.
            // You might run into problems here, if the vector file used
            // was saved in a wrong format. This class currently only supports
            // simple paths! (Meaning: Only strokes, no fills. SVG format. Keep it simple.)
            jassert (icons.size() == iconFileNames.size());
        }

        /**
         * Simple paint override.
         * @param g
         */
        void paint (Graphics& g) override
        {
            Base::paint (g);
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawModulatorIcon (g, *this);
        }

        void mouseDown (const MouseEvent& event) override
        {
            if (event.mods == ModifierKeys::rightButtonModifier)
                if (auto* p = getParameter())
                    p->beginChangeGesture();
        }

        void mouseUp (const MouseEvent& event) override
        {
            if (event.mods == ModifierKeys::rightButtonModifier)
                if (auto* p = getParameter())
                {
                    chooseNext();
                    signalTypeChanged (getCurrentChoiceIndex());
                    p->endChangeGesture();
                }
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
                setChoiceIndex (roundToIntAccurate (p->getValueDenormalized()));
            repaint();
        }

        /**
         * Sets the progress of the modulation.
         * @param proportion A value from 0 to 1.
         */
        void setProgress (float proportion)
        {
            progress = std::max (0.f, std::min (proportion, 1.f));
        }

        float getProgress()
        {
            return progress;
        }

        const Path& getIcon()
        {
            return icons[getCurrentChoiceIndex()];
        }

    private:
        void signalTypeChanged (int idx)
        {
            if (auto p = getParameter())
                p->setValueDenormalized (idx);
        }

    private:
        std::vector<Path> icons;
        float progress;
    };
}
