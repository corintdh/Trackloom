#pragma once
#include <JuceHeader.h>

// A project is a ValueTree, saved as XML in a .trackloom file.
namespace project
{
inline juce::ValueTree makeTrack (const juce::String& name, const juce::String& type)
{
    return { "Track", { { "name", name }, { "type", type }, { "volume", 0.8 }, { "mute", false }, { "solo", false } } };
}

inline juce::ValueTree create (const juce::String& name)
{
    juce::ValueTree p { "TrackloomProject", { { "version", 1 }, { "name", name }, { "tempo", 120.0 } } };
    p.appendChild (makeTrack ("Instrument 1", "Instrument"), nullptr);
    return p;
}

inline bool save (const juce::ValueTree& p, const juce::File& file)
{
    auto xml = p.createXml();
    return xml != nullptr && xml->writeTo (file); // writes a temporary file, then swaps it in
}

// Returns an invalid tree if the file isn't a project this version understands.
inline juce::ValueTree load (const juce::File& file)
{
    auto xml = juce::parseXML (file);
    if (xml == nullptr || ! xml->hasTagName ("TrackloomProject") || xml->getIntAttribute ("version") != 1)
        return {};

    auto p = juce::ValueTree::fromXml (*xml);
    p.setProperty ("tempo", juce::jlimit (20.0, 300.0, xml->getDoubleAttribute ("tempo", 120.0)), nullptr);
    for (auto t : p)
    {
        t.setProperty ("volume", juce::jlimit (0.0, 1.0, static_cast<double> (t["volume"])), nullptr);
        t.setProperty ("mute", static_cast<int> (t["mute"]) != 0, nullptr);
        t.setProperty ("solo", static_cast<int> (t["solo"]) != 0, nullptr);
    }
    return p;
}
}
