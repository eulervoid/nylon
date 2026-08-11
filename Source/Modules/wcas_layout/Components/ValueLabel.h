/*
 *  ValueLabel.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class ValueLabel : public Base,
                       private Slider::Listener,
                       private UnboundedDragger,
                       public Editable,
                       public Nameable
    {
    public:
        /**
         * SizeIds for this component.
         * Use these with LookAndFeel::getProperty
         */
        enum SizeIds {
            fontSize = 0x3600000
        };

        /**
         * Constructor
         * @param base
         * @param labelString Text to be displayed.
         * @param align How to align the text.
         */
        ValueLabel (Base* base, const String& parameterId, const String& uiParameterId, Justification align)
            : Base (base),
              valueAlign (align),
              uiParameterId (uiParameterId)
        {
            // init slider
            slider.setTextBoxStyle (Slider::TextEntryBoxPosition::NoTextBox, false, 0, 0);
            slider.setSliderStyle (Slider::SliderStyle::RotaryVerticalDrag);
            slider.setRange (0, 1);
            slider.setValue (0.5f, sendNotificationSync);
            slider.addListener (this);
            slider.addMouseListener (this, false);
            addAndMakeVisible (slider);

            // register parameters
            registerParameter (parameterId);
            registerUiParameterId (uiParameterId);
            registerUiParameterId (uiValueGaugeId);

            setWantsKeyboardFocus (true);
            addChildComponent (editor);
            editor.setJustification (align);
            editor.setIndents (-1, 1);
            editor.onReturnKey = [this]() {
                try
                {
                    auto text = editor.getText();
                    if (auto* p = getParameter())
                    {
                        p->beginChangeGesture();
                        p->setValueAsString (text);
                        p->endChangeGesture();
                        setDenormalizedParameterFromUi (this->uiParameterId, p->getValueDenormalized());
                    }
                    else
                    {
                        setDenormalizedParameterFromUi (this->uiParameterId, text.getFloatValue());
                    }
                } catch (std::exception const&)
                {
                }
                setEditorVisibility (false);
            };
        }

        void paint (Graphics& g) override
        {
            Nameable::drawName (g);
            if (!editor.isVisible())
            {
                auto b = Nameable::getContentBounds().toFloat();
                if (b.getWidth() > 0 && b.getHeight() > 0)
                    valueLayout.draw (g, b);
            }
        }

        void setEditorVisibility (bool shouldBeVisible) override
        {
            Editable::setEditorVisibility (shouldBeVisible);
            repaint();
        }

        bool keyPressed (const KeyPress& key) override
        {
            Editable::initialKeyStroke (key);
            return true;
        }

        /**
         * Simple resize overload.
         * Most of the work is done in Base::resize
         */
        void resized() override
        {
            Base::resized();
            Nameable::layoutName (getPaddedBounds());

            auto contentSize = Nameable::getContentBounds();
            slider.setBounds (getPaddedBounds());
            slider.setMouseDragSensitivity (std::max (100, getPaddedBounds().getHeight() * 10));
            editor.setBounds (contentSize);
            valueLayout.createLayout (value, contentSize.getWidth(), contentSize.getHeight());

            repaint();
        }

        void lookAndFeelChanged() override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int valueSize = look->getProperty (*this, SizeIds::fontSize, 18);
                int nameSize = look->getProperty (*this, Nameable::fontSize, 18);
                editor.setFont (look->getFont (valueSize));
                Nameable::setFont (look->getFont (nameSize));
                setValueText (currentValue);
            }
        }

        /**
         * Overrides the Base mouseevent.
         * Look for right clicks of the mouse and switches between knobs.
         * Remember to call base classes method.
         * @param event
         */
        void mouseDown (const MouseEvent& event) override
        {
            Base::mouseDown (event);
            startUnboundedDrag();
            if (event.mods == ModifierKeys::Flags::leftButtonModifier && getParameter() != nullptr)
                getParameter()->beginChangeGesture();
        }

        void mouseDoubleClick (const MouseEvent& event) override
        {
            if (auto* p = getParameter())
            {
                p->beginChangeGesture();
                p->restoreDefault();
                p->endChangeGesture();
            }
        }

        /**
         * Overrides the Base mouseevent.
         * Remember to call base classes method.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);
            endUnboundedDrag();
            if (event.mods == ModifierKeys::Flags::leftButtonModifier && getParameter() != nullptr)
                getParameter()->endChangeGesture();
        }

        void focusGained (FocusChangeType cause) override
        {
            Base::focusGained (cause);
            Nameable::setNameState (NameState::highlighted);
            Nameable::layoutName (getPaddedBounds());
            repaint();
        }

        void focusLost (FocusChangeType cause) override
        {
            Base::focusLost (cause);
            Nameable::setNameState (NameState::regular);
            Nameable::layoutName (getPaddedBounds());
            repaint();
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
            {
                slider.setValue (p->getValueNormalized(), dontSendNotification);
                setValueText (p->getValueAsString());

                if (isMouseButtonDown (true))
                    setParameterFromUi (uiValueGaugeId, String (p->getValueAsString()));
            }

            repaint();
        }

        void uiNumberParameterChanged (const String& uiParameterId, const var& valueNormalized, const var& valueDenormalized, const String& formatted) override
        {
            if (uiParameterId != uiValueGaugeId)
            {
                setValueText (formatted);
                slider.setValue (valueNormalized, dontSendNotification);
                repaint();
            }
        }

        void setValueText (const String& valueText)
        {
            currentValue = valueText;

            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                int valueSize = look->getProperty (*this, SizeIds::fontSize, 18);
                value.setText (valueText);
                value.setColour (findColour (juce::Label::textColourId));
                value.setFont (look->getFont (valueSize));
                value.setJustification (valueAlign);

                auto contentSize = Nameable::getContentBounds();
                valueLayout.createLayout (value, contentSize.getWidth(), contentSize.getHeight());
                repaint();
            }
        }

        void startDrag (int id) override
        {
            setAlpha (0.2f);
        }

        void endDrag() override
        {
            setAlpha (1);
        }

        Slider& getValueSlider()
        {
            return slider;
        }

    private:
        /**
         * Slider listener function.
         * @param slider
         */
        void sliderValueChanged (Slider* slider) override
        {
            signalValueChanged (static_cast<float> (slider->getValue()));
        }

        void signalValueChanged (float newValue)
        {
            if (auto* p = getParameter())
                p->setValueNormalized (newValue);
            setParameterFromUi (uiParameterId, slider.getValue());
        }

    public:
        const String uiValueGaugeId = "/valueGauge";

    private:
        juce::Slider slider;
        AttributedString value;
        TextLayout valueLayout;
        Justification valueAlign;
        String uiParameterId;
        String currentValue;
    };
}
