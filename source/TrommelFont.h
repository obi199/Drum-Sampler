#pragma once

#include <JuceHeader.h>
#include <BinaryData.h>

inline juce::Font trommelFont(float height)
{
    static const auto typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::Aerosoldier_otf, BinaryData::Aerosoldier_otfSize);
    return juce::Font(typeface).withHeight(height);
}