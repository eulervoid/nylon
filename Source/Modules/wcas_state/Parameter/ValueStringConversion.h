/*
 *  ValueStringConversion.h
 *  Nylon
 *
 *  Copyright (c) 2018 Joshua Peschke
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

template <typename ValueType = float>
struct ValueStringConversion
{
    enum Type { FLOAT0 = 0,
        FLOAT2,
        TIME,
        PERCENT,
        FREQ,
        SYNCEDDELAY };

    explicit ValueStringConversion (Type conversionType, String unit = "")
        : unit (unit),
          toString (createToStringFunction (conversionType, unit)),
          fromString (createFromStringFunction (conversionType))
    {
    }

    inline const String convert (const ValueType& value) const
    {
        return toString (value);
    }

    inline const ValueType convert (const String& str) const
    {
        return fromString (str);
    }

    const String& getUnit() const { return unit; }

private:
    String unit;
    std::function<String (ValueType)> toString;
    std::function<ValueType (String)> fromString;

    std::function<String (ValueType)> createToStringFunction (Type conversion, const String& unit)
    {
        switch (conversion)
        {
            case Type::PERCENT:
                return [=] (float value) {
                    std::stringstream stream;
                    stream << std::fixed << std::setprecision (0) << value * 100 << " %";
                    return stream.str();
                };

            case Type::FLOAT0:
                return [=] (float value) {
                    std::stringstream stream;
                    stream << std::fixed << std::setprecision (0) << value << " " << unit;
                    return stream.str();
                };

            case Type::FLOAT2:
                return [=] (float value) {
                    std::stringstream stream;
                    stream << std::fixed << std::setprecision (2) << value << " " << unit;
                    return stream.str();
                };

            case Type::TIME:
                return [=] (float value) {
                    std::stringstream stream;
                    if (value + 0.0001f < 1000.0f)
                        stream << std::fixed << std::setprecision (0) << value << " ms";
                    else
                        stream << std::fixed << std::setprecision (2) << value / 1000.0f << " s";

                    return stream.str();
                };

            case Type::FREQ:
                return [=] (float value) {
                    std::stringstream stream;

                    if (value >= 1000.0)
                        stream << std::fixed << std::setprecision (0) << value / 1000.0 << " kHz";
                    else
                        stream << std::fixed << std::setprecision (2) << value << " Hz";

                    return stream.str();
                };

            case Type::SYNCEDDELAY:
                return [=] (float value) {
                    std::array<String, 8> notes { "1/16th", "1/8th", "3/16th", "1/4th", "5/16th", "3/8th", "1/2th", "1/1th" };
                    auto idx = roundToIntAccurate (value) - 1;
                    if (idx < 0)
                        idx = 0;
                    else if (idx > 7)
                        idx = 7;
                    return notes[idx];
                };

            default:
                return [=] (float value) {
                    std::stringstream stream;
                    stream << std::fixed << std::setprecision (2) << value << " " << unit;
                    return stream.str();
                };
        }
    }

    static float parseLeadingNumber (const String& value)
    {
        auto text = value.trim();
        if (text.isEmpty())
            return 0.0f;

        // Allow forms like "12", "12.5", "-3", "1.2kHz", "50 %"
        int i = 0;
        if (text[0] == '+' || text[0] == '-')
            ++i;

        bool sawDigit = false;
        bool sawDot = false;
        while (i < text.length())
        {
            auto c = text[i];
            if (c >= '0' && c <= '9')
            {
                sawDigit = true;
                ++i;
            }
            else if (c == '.' && !sawDot)
            {
                sawDot = true;
                ++i;
            }
            else
            {
                break;
            }
        }

        if (!sawDigit)
            return 0.0f;

        return text.substring (0, i).getFloatValue();
    }

    std::function<ValueType (String)> createFromStringFunction (Type conversion)
    {
        switch (conversion)
        {
            case Type::PERCENT:
                return [] (const String& value) -> float {
                    return parseLeadingNumber (value) / 100.0f;
                };

            case Type::FLOAT0:
            case Type::FLOAT2:
            case Type::FREQ:
                return [] (const String& value) -> float {
                    return parseLeadingNumber (value);
                };

            case Type::TIME:
                return [] (const String& value) -> float {
                    auto text = value.trim().toLowerCase();
                    auto number = parseLeadingNumber (text);
                    if (text.contains ("s") && !text.contains ("ms"))
                        return number * 1000.0f;
                    return number;
                };

            case Type::SYNCEDDELAY:
                return [] (const String& value) -> float {
                    static constexpr const char* notes[] = {
                        "1/16th", "1/8th", "3/16th", "1/4th", "5/16th", "3/8th", "1/2th", "1/1th"
                    };
                    auto text = value.trim().toStdString();
                    for (int i = 0; i < 8; ++i)
                        if (text.find (notes[i]) != std::string::npos)
                            return static_cast<float> (i + 1);
                    return parseLeadingNumber (value);
                };

            default:
                return [] (const String&) -> float {
                    return 0.0f;
                };
        }
    }
};
