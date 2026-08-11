/*
 *  Knob.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class SteppableSlider : public Slider
    {
    public:
        void activateStepping (int numberOfTicks)
        {
            this->numberOfTicks = numberOfTicks;
            stepping = true;
        }

        void deactivateStepping()
        {
            stepping = false;
        }

        double snapValue (double attemptedValue, DragMode dragMode) override
        {
            if (stepping)
            {
                if (attemptedValue > 0.99f)
                    attemptedValue = 0.99f;

                auto step = 1.f / (numberOfTicks);
                auto snapped = std::floor (attemptedValue / step) * step;
                return snapped;
            }
            else
                return attemptedValue;
        }

        bool isStepping()
        {
            return stepping;
        }

        int getNumberOfTicks()
        {
            return numberOfTicks;
        }

    private:
        bool stepping = false;
        int numberOfTicks = 0;
    };

    class Knob : public Base,
                 public DragAndDropTarget,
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
            thickness = 0x3200000
        };

        /**
         * Defines what kind of knob this is.
         */
        enum Type {
            rotary,
            rotaryCentered,
            faderVertical,
            faderVerticalWithHandle,
            faderHorizontal,
            faderHorizontalWithHandle
        };

        class ModulationSlot : public MouseListener
        {
        public:
            ModulationSlot (Knob& parent, std::array<int, 2> acceptedIdRange)
                : parent (parent),
                  acceptedIdRange (acceptedIdRange),
                  modId (0),
                  modType (FaustPluginParameter::UNSIGNED),
                  modAmount (0)
            {
                slider = std::make_unique<SteppableSlider>();
                parent.basicSetupFor (*slider, parent.getType());
                slider->setVisible (false);
                slider->setRange (-1, 1);
                slider->setDoubleClickReturnValue (false, 0);
            }

            /**
             * Defines what modulators this modulation slot accepts.
             * @param id
             * @return
             */
            bool acceptsId (int id)
            {
                if (id < 0)
                    return false;
                else
                    return id >= acceptedIdRange[0] and id <= acceptedIdRange[1];
            }

            /**
             * Updates the modulation for this slot.
             * @param modId
             * @param modType
             * @param amount
             */
            void setModulation (int modId, FaustPluginParameter::ModType modType, float modAmount)
            {
                if (this->modId == modId && this->modType == modType && std::abs (this->modAmount - modAmount) < 0.000001f)
                    return;

                this->modId = modId;
                this->modType = modType;
                this->modAmount = modAmount;
                slider->setValue (modAmount, dontSendNotification);

                if (modId == 0)
                {
                    slider->removeMouseListener (this);
                    slider->setVisible (false);
                }
                else if (!slider->isVisible())
                {
                    slider->setVisible (true);
                    slider->addMouseListener (this, false);
                    slider->setEnabled (slider->isMouseOver (false));
                }
            }

            /**
             * Indicates if this slot is currently responsible for an active modulation.
             * @return
             */
            bool isUsed()
            {
                return slider->isVisible();
            }

            /**
             * If a modulation is active, highlight it.
             * @param event
             */
            void mouseEnter (const MouseEvent& event) override
            {
                if (slider->isVisible())
                {
                    slider->setEnabled (true);
                    parent.repaint();
                }
            }

            /**
             * If left mousebutton was released without dragging (aka clicked)
             * delete this modulation
             * @param event
             */
            void mouseUp (const MouseEvent& event) override
            {
                if (event.mods == ModifierKeys::rightButtonModifier && !event.mouseWasDraggedSinceMouseDown())
                    parent.deleteModulation (this);
            }

            /**
             * If a modulation is active, unhighlight it.
             * @param event
             */
            void mouseExit (const MouseEvent& event) override
            {
                if (slider->isVisible())
                {
                    slider->setEnabled (false);
                    parent.repaint();
                }
            }

            /**
             * Define the size of the slider associated with this modulationSlot
             * @param mouseBounds
             */
            void setMouseBounds (const juce::Rectangle<int>& mouseBounds)
            {
                this->mouseBounds = mouseBounds;
                slider->setBounds (mouseBounds);
            }

            juce::Rectangle<int> getMouseBounds()
            {
                return mouseBounds;
            }

            SteppableSlider& getSlider()
            {
                return *slider;
            }

            float getModAmount()
            {
                return modAmount;
            }

            int getModId()
            {
                return modId;
            }

            FaustPluginParameter::ModType getModType()
            {
                return modType;
            }

            std::array<int, 2>& getAcceptedIdRange()
            {
                return acceptedIdRange;
            }

        private:
            Knob& parent;
            std::array<int, 2> acceptedIdRange;
            std::unique_ptr<SteppableSlider> slider;
            juce::Rectangle<int> mouseBounds;
            int modId;
            FaustPluginParameter::ModType modType;
            float modAmount;
        };

        /**
         * Constructor
         * @param base
         * @param centered Defines wheter or not this knob is centered.
         * A centered knob has its zero value in the middle instead of the top.
         */
        Knob (Base* base, const String& parameterId, const String& uiParameterId, Type type, int numberOfTicks = 0, bool modulatable = true, std::vector<int> excludeModIds = {})
            : Base (base),
              uiParameterId (uiParameterId),
              type (type),
              sliderList(),
              modulatable (modulatable),
              excludeModIds (std::move (excludeModIds))
        {
            registerParameter (parameterId);
            registerUiParameterId (uiValueGaugeId);
            registerUiParameterId (uiParameterId);

            sliderList.push_back (&knob);
            basicSetupFor (knob, type);
            knob.setValue (0.5f, NotificationType::dontSendNotification);

            modulationSlots.emplace_back (*this, std::array<int, 2> { 1, 6 });
            modulationSlots.emplace_back (*this, std::array<int, 2> { 1, 14 });

            sliderList.push_back (&knob);
            for (auto& modSlot : modulationSlots)
                sliderList.push_back (&modSlot.getSlider());

            if (numberOfTicks > 0)
                knob.activateStepping (numberOfTicks);

            setWantsKeyboardFocus (true);
            addChildComponent (editor);
            editor.setIndents (5, 0);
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

            for (auto* slider : sliderList)
                slider->setBounds (Nameable::getContentBounds());

            updateDragSensitivity (Nameable::getContentBounds());
            resetInteractiveAreas (Nameable::getContentBounds().toFloat());

            editor.setBounds (Nameable::getNameBounds());
        }

        /**
         * Simple paint overload.
         * Replaces the paint methods for each unique slider.
         * @param g
         */
        void paint (Graphics& g) override
        {
            if (auto look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
                look->drawKnob (g, *this);

            if (!editor.isVisible())
                Nameable::drawName (g);
        }

        void lookAndFeelChanged() override
        {
            if (auto* look = dynamic_cast<wcas::LookAndFeel*> (&getLookAndFeel()))
            {
                auto font = look->getFont (look->getProperty (*this, Nameable::fontSize, 18));
                editor.setFont (font);
                Nameable::setFont (font);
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

            if (type == Type::rotary || type == Type::rotaryCentered)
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

        void focusGained (FocusChangeType cause) override
        {
            Base::focusGained (cause);
            Nameable::setNameState (NameState::highlighted);
            Nameable::layoutName (getPaddedBounds());
            displayValue();
            repaint();
        }

        void focusLost (FocusChangeType cause) override
        {
            Base::focusLost (cause);
            Nameable::setNameState (NameState::regular);
            Nameable::layoutName (getPaddedBounds());
            repaint();
        }

        /**
         * Overrides the Base mouseevent.
         * Remember to call base classes method.
         * @param event
         */
        void mouseUp (const MouseEvent& event) override
        {
            Base::mouseUp (event);

            if (type == Type::rotary || type == Type::rotaryCentered)
                endUnboundedDrag();

            if (event.mods == ModifierKeys::Flags::leftButtonModifier && getParameter() != nullptr)
                getParameter()->endChangeGesture();
        }

        /**
         * Function to decide if this class accepts the drag n drop source.
         * @param dragSourceDetails
         * @return
         */
        bool isInterestedInDragSource (const SourceDetails& dragSourceDetails) override
        {
            return modulatable;
        }

        /**
         * Called when a drap and drop icon is dropped on this knob.
         * @param dragSourceDetails
         */
        void itemDropped (const SourceDetails& dragSourceDetails) override
        {
            readDropData (dragSourceDetails);
        }

        void linkParameters (std::vector<FaustPluginParameter*> parameters) override
        {
            Base::linkParameters (parameters);
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
            {
                knob.setValue (p->getValueNormalized(), dontSendNotification);
                for (auto& ms : modulationSlots)
                {
                    auto slot = getSlotIndexFor (&ms);
                    auto modId = p->getModId (slot);
                    auto modType = p->getModType (modId);
                    auto modAmount = p->getModAmount (slot);
                    modulationSlots[slot].setModulation (modId, modType, modAmount);
                }

                if (knob.isMouseButtonDown (false))
                    displayValue();
            }

            resetInteractiveAreas (Nameable::getContentBounds().toFloat());
            repaint();
        }

        void uiNumberParameterChanged (const String& uiParameterId, const var& valueNormalized, const var& /**/, const String& /**/) override
        {
            knob.setValue (valueNormalized, dontSendNotification);
            resetInteractiveAreas (getContentBounds().toFloat());
            repaint();
        }

        /**
         * Convenience method for initializing sliders.
         * Sets basic parameters and adds the knob as a listener.
         * @param slider
         */
        void basicSetupFor (Slider& slider, Type asType)
        {
            slider.setTextBoxStyle (Slider::TextEntryBoxPosition::NoTextBox, true, 0, 0);
            slider.setRotaryParameters (3.787f, 8.777f, true);
            slider.setRange (0, 1);
            slider.setDoubleClickReturnValue (false, .5f);
            slider.addListener (this);
            slider.addMouseListener (this, false);
            slider.setSliderStyle (Slider::SliderStyle::RotaryHorizontalVerticalDrag);
            slider.setViewportIgnoreDragFlag (true);
            addAndMakeVisible (slider);
        }

        Type getType()
        {
            return type;
        }

        SteppableSlider& getValueSlider()
        {
            return knob;
        }

        std::vector<ModulationSlot>& getModulationSlots()
        {
            return modulationSlots;
        }

        /**
         * Resets sizes of modulation sliders.
         * These are small areas that are used to adjust modulations.
         * TODO: So far only works for a maximum of 2 modulations.
         */
        void resetInteractiveAreas (Rectangle<float> in)
        {
            juce::Rectangle<int> a, b;
            if (type == Type::rotary || type == Type::rotaryCentered)
            {
                auto bounds = in.removeFromBottom (in.getHeight() * .25f);
                auto step = static_cast<int> (bounds.getWidth() / 3.f);
                a = bounds.removeFromLeft (step).toNearestInt();
                b = bounds.removeFromRight (step).toNearestInt();
            }
            else if (type == Type::faderVertical || type == Type::faderVerticalWithHandle)
            {
                auto size = in.getWidth() * 0.4f;
                a = in.removeFromTop (size).removeFromLeft (size).toNearestInt();
                b = in.removeFromBottom (size).removeFromLeft (size).toNearestInt();
            }
            else if (type == Type::faderHorizontal || type == Type::faderHorizontalWithHandle)
            {
                auto size = in.getHeight() * 0.4f;
                a = in.removeFromLeft (size).removeFromBottom (size).toNearestInt();
                b = in.removeFromRight (size).removeFromBottom (size).toNearestInt();
            }

            int idx = 0;
            for (auto& modulationSlot : modulationSlots)
            {
                if (modulationSlot.isUsed())
                {
                    if (idx == 0)
                        modulationSlot.setMouseBounds (a);
                    else
                        modulationSlot.setMouseBounds (b);
                }
                idx++;
            }
        }

        void activateStepping (int numberOfTicks)
        {
            knob.activateStepping (numberOfTicks);
        }

        void deactivateStepping()
        {
            for (auto* slider : sliderList)
                slider->deactivateStepping();
        }

        /**
         * Frees a modulation slot and informs the associated parameter.
         * @param slot
         */
        void deleteModulation (ModulationSlot* ms)
        {
            auto slot = getSlotIndexFor (ms);
            if (auto* nextMs = getModulationSlotFor (slot + 1))
            {
                if (ms->acceptsId (nextMs->getModId()))
                {
                    signalModulationKnobChanged (slot, nextMs->getModId(), nextMs->getModAmount());
                    signalModulationKnobChanged (slot + 1, 0, 0);
                }
                else
                    signalModulationKnobChanged (slot, 0, 0);
            }
            else
                signalModulationKnobChanged (slot, 0, 0);
        }

        void startDrag (int id) override
        {
            if (!getFreeModulationSlotFor (id) || !modulatable)
                setAlpha (0.2f);
            else
                setAlpha (1);
        }

        void endDrag() override
        {
            setAlpha (1);
        }

    private:
        void displayValue()
        {
            if (auto* p = getParameter())
                setParameterFromUi (uiValueGaugeId, String (p->getValueAsString()));
        }

        /**
         * Reads the drag and drop data and creates a new modulation, if possible
         * @param dragSourceDetails Stores arbitrary data and the source that was dropped onto this target.
         */
        void readDropData (const SourceDetails& dragSourceDetails)
        {
            if (dragSourceDetails.description.isArray())
            {
                auto sd = dragSourceDetails.description.getArray();
                if (sd->size() == 2)
                {
                    int id = sd->getUnchecked (0);
                    if (auto* freeModulationSlot = getFreeModulationSlotFor (id))
                    {
                        getParameter()->beginChangeGesture();
                        signalModulationKnobChanged (getSlotIndexFor (freeModulationSlot), id, 0.2f);
                        getParameter()->endChangeGesture();
                    }
                }
            }
        }

        /**
         * Check if there is a free modulation slot that accepts a specific modulatorID
         * @param modulatorId
         * @return A pointer to a free modulation slot.
         */
        ModulationSlot* getFreeModulationSlotFor (int modulatorId)
        {
            if (std::find (excludeModIds.begin(), excludeModIds.end(), modulatorId) == excludeModIds.end())
                for (auto& modulationSlot : modulationSlots)
                    if (!modulationSlot.isUsed() && modulationSlot.acceptsId (modulatorId))
                        return &modulationSlot;

            return nullptr;
        }

        /**
         * Find a modulationSlot for a given slot index.
         * @param slot
         * @return Best case: A modulation slot. Worst case: nullptr.
         */
        ModulationSlot* getModulationSlotFor (int slot)
        {
            if (slot >= 0 && slot < modulationSlots.size() && modulationSlots[slot].isUsed())
                return &modulationSlots[slot];
            else
                return nullptr;
        }

        /**
         * Return the index of a given modulation slot.
         * @param modulationSlot
         * @return
         */
        int getSlotIndexFor (ModulationSlot* modulationSlot)
        {
            for (int i = 0; i < modulationSlots.size(); i++)
                if (&modulationSlots[i] == modulationSlot)
                    return i;
            return 0;
        }

        /**
         * Slider listener function.
         * Receive updates when either the value knob or a modulation knob changes it's value.
         * @param slider
         */
        void sliderValueChanged (Slider* slider) override
        {
            auto value = static_cast<float> (slider->getValue());

            if (slider == &knob)
                signalValueKnobChanged (value);
            else
                for (auto& ms : modulationSlots)
                    if (slider == &ms.getSlider() && ms.isUsed())
                        signalModulationKnobChanged (getSlotIndexFor (&ms), ms.getModId(), value);
        }

        /**
         * Main value has changed. Inform the parameter.
         * @param value
         */
        void signalValueKnobChanged (float value)
        {
            if (auto* p = getParameter())
                p->setValueNormalized (value);

            setParameterFromUi (uiParameterId, value);
        }

        /**
         * One of the modulation knobs changed value. Notify listeners.
         * @param slot The slot the modulations sits in.
         * @param modulatorIdx The index of the modulator this knob references.
         * @param value The new value of the modulation knob.
         */
        void signalModulationKnobChanged (int slot, int modulatorIdx, float value)
        {
            if (auto* p = getParameter())
                p->setModulation (slot, modulatorIdx, value);
        }

        /**
         * Update the drag sensitivity. Usually used after a resize.
         * @param bounds
         */
        void updateDragSensitivity (const juce::Rectangle<int>& bounds)
        {
            int dragSensitivity = 0;
            switch (type)
            {
                case faderVertical:
                    dragSensitivity = bounds.getHeight();
                    break;
                case faderHorizontal:
                    dragSensitivity = bounds.getWidth();
                    break;
                default:
                    return;
            }

            for (auto s : sliderList)
                s->setMouseDragSensitivity (std::max (dragSensitivity, 100));
        }

    public:
        static constexpr std::array<float, 2> drawingAngles { 3.787f, 8.777f };
        const String uiValueGaugeId = "/valueGauge";

    private:
        String uiParameterId;
        Type type;
        SteppableSlider knob;
        std::vector<ModulationSlot> modulationSlots;
        std::deque<SteppableSlider*> sliderList;
        bool modulatable;
        std::vector<int> excludeModIds;
    };
}
