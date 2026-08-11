/*
 *  LookAndFeel.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "BinaryData.h"

namespace wcas
{

    // Look and Feel usually needs forward declaration,
    // because nearly all UI classes need to include the look and feel for drawing
    // which into would introduce depency loops.
    class Base;
    class Knob;
    class ModulatorIcon;
    class Label;
    class PresetSelector;
    class IconChoice;

    class Handle;
    class BezierForm;
    class BezierView;
    class FilterEditor;
    class ChorusEditor;
    class DelayEditor;
    class RoutingView;

    class AdsrEditor;
    class LfoEditor;
    class Oscilloscope;
    class Textfield;
    class Button;
    class Tag;
    class Indicator;
    class DropTarget;

    struct SharedFonts
    {
        SharedFonts()
        {
            regular = Font (FontOptions { Typeface::createSystemTypefaceFor (BinaryData::DMSansLight_otf, BinaryData::DMSansLight_otfSize) });
            bold = Font (FontOptions { Typeface::createSystemTypefaceFor (BinaryData::DMSansBold_otf, BinaryData::DMSansBold_otfSize) });
        }

        Font regular { FontOptions {} }, bold { FontOptions {} };
    };

    class LookAndFeel : public juce::LookAndFeel_V4
    {
    public:
        enum class DelayDrawing { centered,
            leftAligned,
            rightAligned };

        /**
         * Constructor.
         */
        LookAndFeel();

        /**
         * Draws an object of type base.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawBase (Graphics& g, Base& base);

        /**
         * Draws an object of type base.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawBaseOverChildren (Graphics& g, Base& base);

        /**
         * Draws an object of type bezier view.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawBezierView (Graphics& g, BezierView& bezierView);

        /**
         * Draws an object of type bezier form.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawBezierForm (Graphics& g, BezierForm& bezierForm);

        void drawHandle (Graphics& g, Handle& handle);

        /**
         * Draws an object of type FilterEditor.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawFilterEditor (Graphics& g, FilterEditor& filterEditor);

        /**
         * Draws an object of type ChorusEditor.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawChorusEditor (Graphics& g, ChorusEditor& chorusEditor);

        /**
         * Draws an object of type DelayEditor.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawDelayEditor (Graphics& g, DelayEditor& delayEditor);

        /**
         * Draws an object of type RoutingView.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawRoutingView (Graphics& g, RoutingView& routingView);

        /**
         * Draws an object of type AdsrEditor.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawAdsrEditor (Graphics& g, AdsrEditor& adsrEditor);

        /**
         * Draws an object of type LfoEditor.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawLfoEditor (Graphics& g, LfoEditor& lfoEditor);

        /**
         * Draws an object of type oscilloscope.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawOscilloscope (Graphics& g, Oscilloscope& oscilloscope);

        /**
         * Draws an object of type knob, which is basically 3 sliders.
         * @param g The context to draw in.
         * @param knob The object to draw.
         */
        void drawKnob (Graphics& g, Knob& knob);

        /**
         * Draws a label.
         * @param g The context to draw in.
         * @param knob The object to draw.
         */
        void drawTextLabel (Graphics& graphics, wcas::Label& label);

        /**
         * Draws an object of type ModulatorIcon.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawModulatorIcon (Graphics& g, ModulatorIcon& modulatorIcon);

        /**
         * Draws an object of type ModulatorIcon.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawIconChoice (Graphics& g, IconChoice& iconChoice);

        /**
         * Draws an object of type Indicator.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawIndicator (Graphics& g, Indicator& indicator);

        /**
         * Draws an object of type Indicator.
         * @param g The context to draw in.
         * @param base The object to draw.
         */
        void drawDropTarget (Graphics& g, DropTarget& dropTarget);

        void drawTextfield (Graphics& g, Textfield& textfield);

        void drawButton (Graphics& g, wcas::Button& button);

        Font getFont (int size, float kerning = .05f)
        {
            float newSize = size;
            if (SystemStats::getOperatingSystemType() == SystemStats::Android)
                newSize = size * 0.74f;

            return fonts->regular.withHeight (newSize).withExtraKerningFactor (kerning);
        }

        Font getBoldFont (int size, float kerning = .05f)
        {
            return fonts->bold.withHeight (size).withExtraKerningFactor (kerning);
        }

        /**
         * Empty implementations of juce drawing calls to prevent them from being drawn.
         */
        void drawRotarySlider (Graphics&, int, int, int, int, float, float, float, Slider&) override {};
        void drawLinearSlider (Graphics&, int, int, int, int, float, float, float, const Slider::SliderStyle, Slider&) override {};

        void drawDrawableButton (Graphics&, DrawableButton&, bool, bool) override {}
        void drawTextEditorOutline (Graphics& graphics, int width, int height, TextEditor& editor) override {};
        void fillTextEditorBackground (Graphics& graphics, int width, int height, TextEditor& editor) override {};
        void drawButtonText (Graphics& graphics, TextButton& button, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override {};
        void drawButtonBackground (Graphics& g, juce::Button& button, const Colour& backgroundColour, bool isMouseOverButton, bool isButtonDown) override {};
        Font getTextButtonFont (TextButton& button, int buttonHeight) override;
        CaretComponent* createCaretComponent (Component* keyFocusOwner) override;

        void
            drawScrollbar (Graphics& graphics, ScrollBar& bar, int x, int y, int width, int height, bool isScrollbarVertical, int thumbStartPosition, int thumbSize, bool isMouseOver, bool isMouseDown) override;

        /**
         * Get the lighter modulator colour.
         * @param component The component thats support this.
         * @param modId     ID of the modulator
         * @return
         */
        Colour getModulatorColourLight (Component& component, int modId);

        /**
         * Get the darker modulator colour.
         * @param component The component thats support this.
         * @param modId     ID of the modulator
         * @return
         */
        Colour getModulatorColourDark (Component& component, int modId);

        /**
         * Reads from juce::Component properties. This is a nice of storing data inside existing juce components.
         * @param component
         * @param propertyId
         * @param defaultReturn
         * @return
         */
        var getProperty (Component& component, int propertyId, const var& defaultReturn)
        {
            return component.getProperties().getWithDefault (Identifier (String (propertyId)), defaultReturn);
        }

        Slider::SliderLayout getSliderLayout (Slider& slider) override;

        Font getPopupMenuFont() override;

    private:
        /**
         * Draws a rotary knob.
         * @param g
         * @param knob
         */
        void drawRotary (Graphics& g, Knob& knob);

        /**
         * Draws a fader knob.
         * @param g
         * @param knob
         */
        void drawFader (Graphics& g, Knob& knob);

        /**
         * Converts values of a knob into start and end angles for drawing a rotary knob.
         * @param minValue
         * @param maxValue
         * @param startValue
         * @param proportion
         * @param minAngle
         * @param maxAngle
         * @param bidirectional
         * @return
         */
        std::array<float, 2> getKnobAngles (float minValue, float maxValue, float startValue, float proportion, float minAngle, float maxAngle, FaustPluginParameter::ModType bidirectional);

        /**
         * Draws a knob arc with the given start and end values.
         * @param g
         * @param in
         * @param angles
         * @param strokeType
         * @param colour
         */
        void drawKnobArc (Graphics& g, juce::Rectangle<float> in, std::array<float, 2> angles, PathStrokeType strokeType, Colour colour, bool preventInvisible = false);

        /**
         * A list of horizontal lines. These are later on used to be cut to size.
         * @param bounds
         * @param time
         * @param lineWidth
         * @return
         */
        void drawDelayPath (Graphics& g,
            const juce::Rectangle<float>& bounds,
            float time,
            float feedback,
            float lineWidth,
            DelayDrawing drawMode);

        Path makeLinePath (juce::Point<float> start, juce::Point<float> end)
        {
            Path p;
            p.startNewSubPath (start);
            p.lineTo (end);
            return p;
        }

        Path dotPath (Path& path, float offset, float step, float diameter)
        {
            Path newPath;
            auto halfDiameter = diameter / 2.f;
            auto d = offset;

            while (d < path.getLength())
            {
                auto p = path.getPointAlongPath (d);
                newPath.addRectangle (p.x - halfDiameter, p.y - halfDiameter, diameter, diameter);
                d += step;
            }

            return newPath;
        }

        /**
         * Handy method for creating a sine wave path.
         * @param periods       The number of periods you want to draw.
         * @param phase         The phase of the wave in the range of 0 to 1
         * @param detail        The interval at which path points should be created. The loop goes from 0 to periods.
         * @param distortion    A function that distorts the output. The return value should be between 0 and 1.
         * @return              A path with a width of 1 and ideally a height of 1 (depending on the distortion function).
         */
        Path getWaveform (Wave waveType, float periods, float phase, float detail = .1f, std::function<float (float position)> distortion = nullptr);

        /**
         * Draws a solid circle.
         * @param g         The context to draw in to.
         * @param center    The center point of the circle
         * @param diameter  The diameter of the circle.
         */
        void fillCircle (Graphics& g, juce::Point<float> center, float diameter)
        {
            auto t = static_cast<int> (-diameter / 2.f);
            auto pos = center.translated (t, t);
            g.fillEllipse (pos.getX(), pos.getY(), diameter, diameter);
        }

        /**
         * Draws an outlined circle.
         * @param g         The context to draw in to.
         * @param center    The center point of the circle
         * @param diameter  The diameter of the circle.
         * @param size      The size of the outline.
         */
        void drawCircle (Graphics& g, juce::Point<float> center, float diameter, float size)
        {
            auto t = static_cast<int> (-diameter / 2.f);
            auto pos = center.translated (t, t);
            g.drawEllipse (pos.getX(), pos.getY(), diameter, diameter, size);
        }

        /**
         * For drawing wavetable, we use pre-initialized lookups.
         */
        void initializeWaveLookups()
        {
            waves[Wave::sine].initialise ([] (float x) {
                return std::sin (x / static_cast<float> (1000) * MathConstants<float>::pi * 2);
            },
                1000);

            waves[Wave::square].initialise ([] (float x) {
                if (x < 500)
                    return 1.0f;
                else
                    return -1.0f;
            },
                1000);

            waves[Wave::saw].initialise ([] (float x) {
                return (2 * x / 1000.0f) - 1.0f;
            },
                1000);

            waves[Wave::sawInv].initialise ([] (float x) {
                return -1.0f * ((2 * x / 1000.0f) - 1.0f);
            },
                1000);
        }

        void drawBezierPath (Graphics& g,
            const std::vector<juce::Point<float>>& bezierPoints,
            float thickness);

        void drawFilterPath (Graphics& g,
            const juce::Rectangle<float>& bounds,
            float normalizedFrequency,
            float normalizedResonance,
            FilterType type,
            FilterSlope slope,
            float thickness);

        void drawChorusHeader (Graphics& g,
            const juce::Rectangle<float>& bounds,
            float offsetPosition,
            const Colour& colour);

        void drawChorusWaveform (Graphics& g,
            const juce::Rectangle<float>& bounds,
            float hz,
            float phase,
            float thickness);

    private:
        std::unordered_map<Wave, juce::dsp::LookupTable<float>, EnumClassHash> waves;
        Path triangle;
        SharedResourcePointer<SharedFonts> fonts;
    };

}
