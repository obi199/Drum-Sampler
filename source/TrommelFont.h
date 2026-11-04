#pragma once

#include <JuceHeader.h>
#include <BinaryData.h>

inline juce::Font trommelFont(float height)
{
    static const auto typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::FreedomStreet_otf, BinaryData::FreedomStreet_otfSize);
    return juce::Font(typeface).withHeight(height);
}