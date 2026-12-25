// Standalone tests and WAV renderer. Build from the repository root:
//   g++ -std=c++20 src/synth/tests/SynthTests.cpp -o synth-tests
// Run: ./synth-tests            (tests only)
//      ./synth-tests out-folder (tests, then writes WAV samples into an existing folder)
#include "../SynthVoice.h"
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

using namespace trackloom::synth;

static int failures = 0;
static void check (bool ok, const char* what)
{
    if (! ok) { std::printf ("FAIL: %s\n", what); ++failures; }
}

static void testOscillator()
{
    for (auto wave : { Waveform::sine, Waveform::square, Waveform::sawtooth })
        for (double rate : { 44100.0, 48000.0, 96000.0 })
            for (double hz : { 55.0, 440.0, 4000.0 })
            {
                Oscillator o;
                o.setWaveform (wave);
                o.prepare (rate);
                o.setFrequency (hz);
                float previous = o.nextSample(), peak = 0.0f;
                double sum = 0.0;
                int rises = 0;
                const int total = static_cast<int> (rate) * 2;
                for (int i = 0; i < total; ++i)
                {
                    const float v = o.nextSample();
                    if (previous < 0.0f && v >= 0.0f) ++rises;
                    peak = std::max (peak, std::abs (v));
                    sum += v;
                    previous = v;
                }
                check (std::abs (rises / 2.0 - hz) <= 1.0, "pitch is correct");
                check (peak <= 1.001f && peak > 0.75f, "level is in range");
                check (std::abs (sum / total) < 0.01, "no constant offset");
            }

    Oscillator o;
    o.prepare (48000.0);
    for (auto wave : { Waveform::square, Waveform::sawtooth })
        for (double hz : { -5.0, 0.0, 1.0e9, std::numeric_limits<double>::quiet_NaN() })
        {
            o.setWaveform (wave);
            o.setFrequency (hz);
            for (int i = 0; i < 1000; ++i)
                check (std::abs (o.nextSample()) <= 1.001f, "bad input stays in range");
        }
}

static void testEnvelopeTransitions()
{
    Envelope::Settings settings;
    settings.attackSeconds = 0.01;
    settings.decaySeconds = 0.10;
    settings.sustainLevel = 0.20;
    settings.releaseSeconds = 0.10;

    Envelope envelope;
    envelope.prepare (48000.0);
    envelope.setSettings (settings);
    envelope.noteOn();
    for (int i = 0; i < 1000; ++i)
        envelope.nextSample();

    // Raising sustain above the current decay level must glide, not jump.
    settings.sustainLevel = 0.95;
    envelope.setSettings (settings);
    const float before = envelope.nextSample();
    const float after = envelope.nextSample();
    check (after > before && after - before < 0.01f,
           "raising sustain during decay is smoothed");

    // A repeated note-off must not recalculate the release slope.
    Envelope singleOff, repeatedOff;
    singleOff.prepare (48000.0);
    repeatedOff.prepare (48000.0);
    singleOff.setSettings (settings);
    repeatedOff.setSettings (settings);
    singleOff.noteOn();
    repeatedOff.noteOn();
    for (int i = 0; i < 1000; ++i)
    {
        singleOff.nextSample();
        repeatedOff.nextSample();
    }
    singleOff.noteOff();
    repeatedOff.noteOff();
    for (int i = 0; i < 1000; ++i)
    {
        singleOff.nextSample();
        repeatedOff.nextSample();
    }
    repeatedOff.noteOff();
    for (int i = 0; i < 4000; ++i)
    {
        singleOff.nextSample();
        repeatedOff.nextSample();
    }
    check (! singleOff.isActive() && ! repeatedOff.isActive(),
           "repeated note-off does not prolong release");
}

static void testVoice()
{
    SynthVoice v;
    v.prepare (48000.0);
    check (! v.isActive() && v.nextSample() == 0.0f, "silent before a note");

    v.noteOn (69, 0.0f);
    check (! v.isActive() && v.nextSample() == 0.0f,
           "zero-velocity note-on does not activate a voice");

    v.noteOn (69, 1.0f);
    float previous = 0.0f, biggestJump = 0.0f;
    auto run = [&] (int count)
    {
        for (int i = 0; i < count; ++i)
        {
            const float x = v.nextSample();
            biggestJump = std::max (biggestJump, std::abs (x - previous));
            previous = x;
        }
    };
    run (24000);
    v.noteOff();
    run (2000);
    v.noteOn (69, 0.3f); // restart while still fading out
    run (4800);
    v.noteOff();
    run (12000);
    check (! v.isActive() && previous == 0.0f, "note ends in silence");
    check (biggestJump < 0.08f, "no sudden jumps (clicks) on a sine note");

    v.noteOn (60, 1.0f);
    v.noteOff(); // released before any sample played
    for (int i = 0; i < 10; ++i) v.nextSample();
    check (! v.isActive(), "instant release does not hang");

    v.noteOn (60, 1.0f);
    for (int i = 0; i < 100; ++i) v.nextSample();
    v.noteOn (60, 0.0f); // MIDI velocity zero is note-off
    check (v.isActive(), "zero-velocity note-on releases an active voice");
    for (int i = 0; i < 12000; ++i) v.nextSample();
    check (! v.isActive(), "zero-velocity note-on eventually ends the voice");
}

static void writeWav (const std::string& path, const std::vector<float>& samples)
{
    std::ofstream f (path, std::ios::binary);
    auto put = [&f] (std::uint32_t value, int bytes)
    {
        for (int i = 0; i < bytes; ++i) f.put (static_cast<char> ((value >> (8 * i)) & 0xff));
    };
    const auto dataBytes = static_cast<std::uint32_t> (samples.size() * 2);
    f << "RIFF"; put (36 + dataBytes, 4); f << "WAVEfmt ";
    put (16, 4); put (1, 2); put (1, 2); put (48000, 4); put (96000, 4); put (2, 2); put (16, 2);
    f << "data"; put (dataBytes, 4);
    for (float s : samples)
        put (static_cast<std::uint16_t> (static_cast<std::int16_t> (std::clamp (s, -1.0f, 1.0f) * 32767.0f)), 2);
    f.close();
    check (! f.fail(), "WAV file written");
}

int main (int argc, char** argv)
{
    testOscillator();
    testEnvelopeTransitions();
    testVoice();

    if (argc > 1)
    {
        const std::pair<Waveform, const char*> waves[] {
            { Waveform::sine, "sine" }, { Waveform::square, "square" }, { Waveform::sawtooth, "sawtooth" } };

        for (const auto& [wave, name] : waves)
        {
            SynthVoice v;
            v.prepare (48000.0);
            v.setWaveform (wave);
            std::vector<float> out;
            for (int note : { 57, 60, 64, 69 }) // A minor arpeggio
            {
                v.noteOn (note, 0.3f);
                for (int i = 0; i < 19200; ++i) out.push_back (v.nextSample());
                v.noteOff();
                for (int i = 0; i < 12000; ++i) out.push_back (v.nextSample());
            }
            writeWav (std::string (argv[1]) + "/trackloom-" + name + ".wav", out);
        }
    }

    std::printf (failures == 0 ? "All synth tests passed\n" : "%d failures\n", failures);
    return failures == 0 ? 0 : 1;
}
