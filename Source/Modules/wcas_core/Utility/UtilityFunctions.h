/*
 *  UtilityFunctions.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    enum class Wave { sine,
        square,
        saw,
        sawInv };
    enum class FilterType { lowpass,
        hipass };
    enum class FilterSlope { db12,
        db24 };

    const String drawModulationId = "/preferences/ui/draw_modulation";
    const String renderDetailId = "/preferences/ui/render_detail";

    const int uiUpdateFrequency = 30;
    const float floatCompare = 0.000001f;

    struct EnumClassHash
    {
        template <typename T>
        std::size_t operator() (T t) const
        {
            return static_cast<std::size_t> (t);
        }
    };

    namespace file
    {

        inline const File getUserDataDirectory()
        {
#ifdef JucePlugin_Name
            String name (JucePlugin_Name);
#else
            String name (JUCEApplication::getInstance()->getApplicationName());
#endif

            auto userApplicationDataDirectory = File::getSpecialLocation (File::SpecialLocationType::userApplicationDataDirectory);
            File userDataDirectory;

            if ((SystemStats::getOperatingSystemType() & SystemStats::MacOSX) != 0)
                userDataDirectory = userApplicationDataDirectory.getChildFile ("Application Support/Wave Casual/" + name);
            else if ((SystemStats::getOperatingSystemType() & SystemStats::Windows) != 0)
                userDataDirectory = userApplicationDataDirectory.getChildFile ("Wave Casual/" + name);
            else
                userDataDirectory = userApplicationDataDirectory.getChildFile ("Wave Casual/" + name);

            if (!userDataDirectory.exists())
                userDataDirectory.createDirectory();

            return userDataDirectory;
        }

        inline const File getGlobalDataDirectory()
        {
#ifdef JucePlugin_Name
            String name (JucePlugin_Name);
#else
            String name (JUCEApplication::getInstance()->getApplicationName());
#endif

            auto globalApplicationDataDirectory = File::getSpecialLocation (File::SpecialLocationType::commonApplicationDataDirectory);
            File globalDataDirectory;

            if ((SystemStats::getOperatingSystemType() & SystemStats::MacOSX) != 0)
                globalDataDirectory = globalApplicationDataDirectory.getChildFile ("Application Support/Wave Casual/" + name);
            else if ((SystemStats::getOperatingSystemType() & SystemStats::Windows) != 0)
                globalDataDirectory = globalApplicationDataDirectory.getChildFile ("Wave Casual/" + name);
            else
                globalDataDirectory = getUserDataDirectory();

            if (!globalDataDirectory.exists())
                globalDataDirectory.createDirectory();

            return globalDataDirectory;
        }

        inline const File getUiStateFile()
        {
            return getUserDataDirectory().getChildFile ("uistate");
        }

        inline const File getLocalPresetDirectory()
        {
            return getUserDataDirectory().getChildFile ("Presets");
        }

        inline const File getGlobalPresetDirectory()
        {
            return getGlobalDataDirectory().getChildFile ("Presets");
        }

        inline const File getLogDirectory()
        {
            auto logDir = getUserDataDirectory().getChildFile ("logs");
            if (!logDir.exists())
                logDir.createDirectory();
            return logDir;
        }
    }

    namespace json
    {

        /**
         * Get a boolean property from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The bool value.
         */
        bool getBool (Json& from, const String& propertyName, bool defaultReturn = true);

        /**
         * Get a string property from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The string value.
         */
        String getString (Json& from, const String& propertyName, String defaultReturn = "");

        /**
         * Get an integer property from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The integer value.
         */
        int getInt (Json& from, const String& propertyName, int defaultReturn = 0);

        /**
         * Get an integer property from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The integer value.
         */
        float getFloat (Json& from, const String& propertyName, float defaultReturn = 1);

        std::vector<String> getStringVector (Json& from, const String& propertyName, const std::vector<String>& defaultReturn = {});

        std::vector<int> getIntVector (Json& from, const String& propertyName, std::vector<int> defaultReturn = {});

        /**
         * Get an array of size two from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return
         */
        std::array<float, 2> getFloatPair (Json& from, const String& propertyName, const std::array<float, 2>& defaultReturn = { 0, 0 });

        /**
         * Get an array of size four from a json object.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return
         */
        std::array<int, 4> getFoursidedSize (Json& from, const String& propertyName, const std::array<int, 4>& defaultReturn = { 0, 0, 0, 0 });

        /**
         * Get an anchor from a json object.
         * Since there is no build in method to transform these directly a lot of if statements are used.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The anchor/rectanglePlacement.
         */
        RectanglePlacement getAnchor (Json& from, const String& propertyName, const RectanglePlacement& defaultReturn = RectanglePlacement::centred | RectanglePlacement::doNotResize);

        /**
         * Get an alignment from a json object.
         * Since there is no build in method to transform these directly a lot of if statements are used.
         * @param from The json object.
         * @param propertyName The name of the property.
         * @param defaultReturn The default value to return, if the property wasn't found or was of wrong type.
         * @return The alignment/justification.
         */
        Justification getAlign (Json& from, const String& propertyName, const Justification& defaultReturn = Justification::centred);

        bool has (const Json& json, const String& property);

        bool has (const Json& json, const std::vector<String>& properties);
    }

    namespace path
    {

        template <typename T>
        Path lineToPath (Line<T> line)
        {
            Path p;
            p.startNewSubPath (line.getStart());
            p.lineTo (line.getEnd());
            return p;
        }

        Path blend (Path& a, Path& b, float proportion, int steps = 100);
    }

    /**
     * Tries to find a drawable in juces binary data.
     * @param iconFileName The name of the icon file. Looks like "name_svg"
     * @return The pointer to a drawable. You have to manage ownership!
     */
    std::unique_ptr<Drawable> getDrawable (const String& iconFileName);

    /**
     * Tries to create a path from juces binary data.
     * @param iconFileName The name of the icon file. Looks like "name_svg"
     * @return The created path.
     */
    Path getPath (const String& iconFileName);

    /**
     * Colour all strokes and fills of this drawable.
     * @param drawable
     * @param newColour
     */
    void colourAll (Drawable* drawable, Colour newColour);

    /**
     * Colour all strokes of this drawable.
     * @param drawable
     * @param newColour
     */
    void colourAllStrokes (Drawable* drawable, Colour newColour);

    /**
     * Colour all fills of this drawable.
     * @param drawable
     * @param newColour
     */
    void colourAllFills (Drawable* drawable, Colour newColour);

    void setStrokeSize (Drawable* drawable, float size);

    /**
     * Convert a list of 1, 2 or 4 values to an array of size 4.
     * The layout of the resulting array is [left, right, top, bottom]
     * @tparam T The type of values used.
     * @param value A list of values. Should be 1, 2 or 4 values.
     * @return An array of 4 values.
     */
    template <typename T>
    inline std::array<T, 4> makeFourSided (std::vector<T> value)
    {
        std::array<T, 4> four { 0, 0, 0, 0 };
        if (value.size() == 1)
        {
            four.fill (value[0]);
        }
        else if (value.size() == 2)
        {
            four[0] = value[0];
            four[1] = value[0];
            four[2] = value[1];
            four[3] = value[1];
        }
        else if (value.size() == 4)
        {
            std::copy_n (std::make_move_iterator (value.begin()), 4, four.begin());
        }
        return four;
    }

    /**
     * Computes the proportion of a value between min and max.
     * @param value
     * @param min
     * @param max
     * @return
     */
    template <typename T>
    inline T map (T value, T minSrc, T maxSrc, T minDest, T maxDest)
    {
        if (maxSrc == minSrc)
            return minDest;
        value = std::max (minSrc, std::min (value, maxSrc));
        auto proportion = (value - minSrc) / (maxSrc - minSrc);
        return minDest + proportion * (maxDest - minDest);
    }

    template <typename T>
    inline T clamp (T value, T min, T max)
    {
        return jmin (max, jmax (min, value));
    }

    inline bool isNearZero (const std::vector<float>& data, float threshold)
    {
        bool silent = true;
        for (auto d : data)
            if (std::fabs (d) > threshold)
            {
                silent = false;
                break;
            }
        return silent;
    }

    /**
     * Converts a HEX colour to a juce Colour.
     * @param colourString The HEX string looks something like this: 0xff001122
     * @return A juce colour to be used when drawing.
     */
    inline juce::Colour colourFromString (const String& colourString)
    {
        return juce::Colour (colourString.getHexValue32());
    }

    namespace rect
    {

        /**
         * Center a rectangle inside another rectangle.
         * @tparam T
         * @param bounds The bounds to change the position of.
         * @param in The bounds to use as a reference.
         * @return The new, centered bounds.
         */
        template <typename T>
        juce::Rectangle<T> center (juce::Rectangle<T> bounds, juce::Rectangle<T> in)
        {
            return RectanglePlacement (RectanglePlacement::centred | RectanglePlacement::doNotResize).appliedTo (bounds, in);
        }

        /**
         * Align a rectangle to the left inside another rectangle.
         * @tparam T
         * @param bounds The bounds to change the position of.
         * @param in The bounds to use as a reference.
         * @return
         */
        template <typename T>
        juce::Rectangle<T> alignLeft (juce::Rectangle<T> bounds, juce::Rectangle<T> in)
        {
            return RectanglePlacement (RectanglePlacement::xLeft | RectanglePlacement::yMid | RectanglePlacement::doNotResize).appliedTo (bounds, in);
        }

        /**
         * Align a rectangle to the right inside another rectangle.
         * @tparam T
         * @param bounds The bounds to change the position of.
         * @param in The bounds to use as a reference.
         * @return
         */
        template <typename T>
        juce::Rectangle<T> alignRight (juce::Rectangle<T> bounds, juce::Rectangle<T> in)
        {
            return RectanglePlacement (RectanglePlacement::xRight | RectanglePlacement::yMid | RectanglePlacement::doNotResize).appliedTo (bounds, in);
        }

        /**
         * Align a rectangle to the right inside another rectangle.
         * @tparam T
         * @param bounds The bounds to change the position of.
         * @param in The bounds to use as a reference.
         * @return
         */
        template <typename T>
        juce::Rectangle<T> alignTop (juce::Rectangle<T> bounds, juce::Rectangle<T> in)
        {
            return RectanglePlacement (RectanglePlacement::xMid | RectanglePlacement::yTop | RectanglePlacement::doNotResize).appliedTo (bounds, in);
        }

        /**
         * Align a rectangle to the right inside another rectangle.
         * @tparam T
         * @param bounds The bounds to change the position of.
         * @param in The bounds to use as a reference.
         * @return
         */
        template <typename T>
        juce::Rectangle<T> alignBottom (juce::Rectangle<T> bounds, juce::Rectangle<T> in)
        {
            return RectanglePlacement (RectanglePlacement::xMid | RectanglePlacement::yBottom | RectanglePlacement::doNotResize).appliedTo (bounds, in);
        }

        /**
         * Makes bounds square. Uses the smaller side to create the square.
         * @tparam T
         * @param bounds The input bounds. Usually not square.
         * @return Square bounds.
         */
        template <typename T>
        juce::Rectangle<T> square (juce::Rectangle<T> bounds)
        {
            return (bounds.getWidth() < bounds.getHeight()) ? bounds.withHeight (bounds.getWidth()) : bounds.withWidth (bounds.getHeight());
        }

        template <typename T>
        juce::Point<T> top (juce::Rectangle<T> r)
        {
            return juce::Point<T> (r.getCentreX(), r.getY());
        }

        template <typename T>
        juce::Point<T> left (juce::Rectangle<T> r)
        {
            return juce::Point<T> (r.getX(), r.getCentreY());
        }

        template <typename T>
        juce::Point<T> bottom (juce::Rectangle<T> r)
        {
            return juce::Point<T> (r.getCentreX(), r.getBottom());
        }

        template <typename T>
        juce::Point<T> right (juce::Rectangle<T> r)
        {
            return juce::Point<T> (r.getRight(), r.getCentreY());
        }

        template <typename T>
        Line<T> verticalCenterLine (juce::Rectangle<T> r)
        {
            return Line<T> (bottom (r), top (r));
        }

        template <typename T>
        Line<T> horizontalCenterLine (juce::Rectangle<T> r)
        {
            return Line<T> (left (r), right (r));
        }

        template <typename T>
        Line<T> topEdge (juce::Rectangle<T> r)
        {
            return Line<T> (r.getTopLeft(), r.getTopRight());
        }

        template <typename T>
        Line<T> bottomEdge (juce::Rectangle<T> r)
        {
            return Line<T> (r.getBottomLeft(), r.getBottomRight());
        }

        template <typename T>
        Line<T> leftEdge (juce::Rectangle<T> r)
        {
            return Line<T> (r.getTopLeft(), r.getBottomLeft());
        }

        template <typename T>
        Line<T> rightEdge (juce::Rectangle<T> r)
        {
            return Line<T> (r.getTopRight(), r.getBottomRight());
        }

        template <typename T>
        T relativeToWidth (juce::Rectangle<T> r, float proportion)
        {
            return r.getWidth() * proportion;
        }

        template <typename T>
        T relativeToHeight (juce::Rectangle<T> r, float proportion)
        {
            return r.getHeight() * proportion;
        }

        template <typename T>
        juce::Point<T> toRelative (juce::Rectangle<T> r, juce::Point<T> p)
        {
            return { (p.x - r.getX()) / r.getWidth(), (p.y - r.getY()) / r.getHeight() };
        }
    }

    namespace bezier
    {

        inline std::vector<juce::Point<float>> morphPoints (const std::vector<juce::Point<float>>& a,
            const std::vector<juce::Point<float>>& b,
            const float proportion)
        {
            if (a.size() != a.size())
            {
                DBG ("These forms do not have the same number of points!");
                return {};
            }

            std::vector<juce::Point<float>> morphed;
            for (int idx = 0; idx < a.size(); idx++)
            {
                Line<float> l (a[idx].toFloat(), b[idx].toFloat());
                morphed.push_back (l.getPointAlongLineProportionally (proportion));
            }

            return morphed;
        }
    }
}
