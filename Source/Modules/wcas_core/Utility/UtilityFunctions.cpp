/*
 *  UtilityFunctions.cpp
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "wcas_core.h"
#include "BinaryData.h"
#include <functional>

bool wcas::json::getBool (Json& from, const String& propertyName, bool defaultReturn)
{
    auto& jsonBool = from[propertyName.toStdString()];
    if (jsonBool.is_null() || !jsonBool.is_boolean())
        return defaultReturn;
    return jsonBool;
}

String wcas::json::getString (Json& from, const String& propertyName, String defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_string())
        return defaultReturn;
    return p.get<std::string>();
}

int wcas::json::getInt (Json& from, const String& propertyName, const int defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_number())
        return defaultReturn;
    return p;
}

float wcas::json::getFloat (Json& from, const String& propertyName, float defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_number())
        return defaultReturn;
    return p;
}

std::vector<String> wcas::json::getStringVector (Json& from, const String& propertyName, const std::vector<String>& defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_array())
        return defaultReturn;

    std::vector<String> v;
    for (const auto& s : p.get<std::vector<std::string>>())
        v.emplace_back (s);

    return v;
}

std::vector<int> wcas::json::getIntVector (Json& from, const String& propertyName, const std::vector<int> defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_array())
        return defaultReturn;
    return p.get<std::vector<int>>();
}

std::array<float, 2> wcas::json::getFloatPair (Json& from, const String& propertyName, const std::array<float, 2>& defaultReturn)
{
    auto& p = from[propertyName.toStdString()];
    if (p.is_null() || !p.is_array())
        return defaultReturn;

    std::array<float, 2> floatPair;
    std::copy_n (std::make_move_iterator (p.get<std::vector<float>>().begin()), 2, floatPair.begin());
    return floatPair;
}

std::array<int, 4> wcas::json::getFoursidedSize (Json& from, const String& propertyName, const std::array<int, 4>& defaultReturn)
{
    auto& jsonFoursided = from[propertyName.toStdString()];
    if (jsonFoursided.is_null() || !jsonFoursided.is_array())
        return defaultReturn;

    return wcas::makeFourSided (jsonFoursided.get<std::vector<int>>());
}

juce::RectanglePlacement wcas::json::getAnchor (Json& from, const String& propertyName, const RectanglePlacement& defaultReturn)
{
    auto jsonAnchor = from[propertyName.toStdString()];
    if (jsonAnchor == nullptr)
        return defaultReturn;

    RectanglePlacement anchor;
    if (jsonAnchor == "topLeft")
        anchor = RectanglePlacement::yTop | RectanglePlacement::xLeft | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "top")
        anchor = RectanglePlacement::yTop | RectanglePlacement::xMid | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "topRight")
        anchor = RectanglePlacement::yTop | RectanglePlacement::xRight | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "left")
        anchor = RectanglePlacement::yMid | RectanglePlacement::xLeft | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "center")
        anchor = RectanglePlacement::centred | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "right")
        anchor = RectanglePlacement::yMid | RectanglePlacement::xRight | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "bottomLeft")
        anchor = RectanglePlacement::yBottom | RectanglePlacement::xLeft | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "bottom")
        anchor = RectanglePlacement::yBottom | RectanglePlacement::xMid | RectanglePlacement::doNotResize;
    else if (jsonAnchor == "bottomRight")
        anchor = RectanglePlacement::yBottom | RectanglePlacement::xRight | RectanglePlacement::doNotResize;
    else
    {
        jassertfalse;
        DBG ("Unknown type of anchor. Ignoring property. Was: " + jsonAnchor.get<std::string>());
        return defaultReturn;
    }

    return anchor;
}

Justification wcas::json::getAlign (Json& from, const String& propertyName, const Justification& defaultReturn)
{
    auto jsonAlign = from[propertyName.toStdString()];
    if (jsonAlign.is_null() || !jsonAlign.is_string())
        return defaultReturn;

    Justification align = defaultReturn;

    if (jsonAlign == "topLeft")
        align = Justification::topLeft;
    else if (jsonAlign == "top")
        align = Justification::centredTop;
    else if (jsonAlign == "topRight")
        align = Justification::topRight;
    else if (jsonAlign == "left")
        align = Justification::centredLeft;
    else if (jsonAlign == "center")
        align = Justification::centred;
    else if (jsonAlign == "right")
        align = Justification::centredRight;
    else if (jsonAlign == "bottomLeft")
        align = Justification::bottomLeft;
    else if (jsonAlign == "bottom")
        align = Justification::centredBottom;
    else if (jsonAlign == "bottomRight")
        align = Justification::bottomRight;
    else
    {
        DBG ("Align value is not a valid option. Ignoring property. Was: " + jsonAlign.get<std::string>());
        jassertfalse;
        return defaultReturn;
    }

    return align;
}

bool wcas::json::has (const Json& json, const String& property)
{
    return json.find (property) != json.end();
}

bool wcas::json::has (const Json& json, const std::vector<String>& properties)
{
    for (auto& property : properties)
        if (!wcas::json::has (json, property))
            return false;
    return true;
}

Path wcas::path::blend (Path& a, Path& b, float proportion, int steps)
{
    float aStep = a.getLength() / steps;
    float bStep = b.getLength() / steps;

    Path p;
    for (int i = 0; i <= steps; i++)
    {
        Line<float> l (a.getPointAlongPath (i * aStep), b.getPointAlongPath (i * bStep));
        auto blended = l.getPointAlongLineProportionally (proportion);
        if (i == 0)
            p.startNewSubPath (blended);
        else
            p.lineTo (blended);
    }

    return p;
}

namespace
{
    Path findFirstPath (const Drawable& drawable)
    {
        if (auto* drawablePath = dynamic_cast<const DrawablePath*> (&drawable))
            return drawablePath->getPath();

        if (auto* composite = dynamic_cast<const DrawableComposite*> (&drawable))
        {
            for (int i = 0; i < composite->getNumChildren(); ++i)
            {
                auto path = findFirstPath (composite->getChild (i));

                if (!path.isEmpty())
                    return path;
            }
        }

        return {};
    }

    void forEachDrawable (Drawable* drawable, const std::function<void (Drawable&)>& fn)
    {
        if (drawable == nullptr)
            return;

        fn (*drawable);

        if (auto* composite = dynamic_cast<DrawableComposite*> (drawable))
            for (int i = 0; i < composite->getNumChildren(); ++i)
                forEachDrawable (&composite->getChild (i), fn);
    }
}

std::unique_ptr<Drawable> wcas::getDrawable (const String& iconFileName)
{
    int size = 0;
    if (auto* svgData = BinaryData::getNamedResource (iconFileName.toRawUTF8(), size))
        return Drawable::createFromSVGString (String::createStringFromData (svgData, (size_t) size));
    return nullptr;
}

Path wcas::getPath (const String& iconFileName)
{
    if (auto drawable = wcas::getDrawable (iconFileName))
        return findFirstPath (*drawable);
    return {};
}

void wcas::colourAll (Drawable* drawable, Colour newColour)
{
    colourAllStrokes (drawable, newColour);
    colourAllFills (drawable, newColour);
}

void wcas::colourAllStrokes (Drawable* drawable, Colour newColour)
{
    forEachDrawable (drawable, [newColour] (Drawable& d) {
        if (auto* ds = dynamic_cast<DrawableShape*> (&d))
            if (!ds->getStrokeFill().isInvisible())
                ds->setStrokeFill (FillType (newColour));
    });
}

void wcas::colourAllFills (Drawable* drawable, Colour newColour)
{
    forEachDrawable (drawable, [newColour] (Drawable& d) {
        if (auto* ds = dynamic_cast<DrawableShape*> (&d))
            if (!ds->getFill().isInvisible())
                ds->setFill (FillType (newColour));
    });
}

void wcas::setStrokeSize (Drawable* drawable, float size)
{
    forEachDrawable (drawable, [size] (Drawable& d) {
        if (auto* ds = dynamic_cast<DrawableShape*> (&d))
            ds->setStrokeType (PathStrokeType (size));
    });
}
