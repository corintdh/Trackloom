#pragma once
#include "Envelope.h"
#include "Oscillator.h"

namespace trackloom::synth
{
// One playable note: oscillator -> envelope -> level.
// Change the waveform between notes; switching mid-note can click.
class SynthVoice
{
public:
    void prepare (double sampleRate) noexcept
    {
        oscillator.prepare (sampleRate);
        envelope.prepare (sampleRate);
    }

    void setWaveform (Waveform w) noexcept                  { oscillator.setWaveform (w); }
    void setEnvelope (const Envelope::Settings& s) noexcept { envelope.setSettings (s); }

    // MIDI note numbers: 60 is middle C, 69 is A (440 Hz). velocity is 0 to 1.
    void noteOn (int midiNote, float velocity) noexcept
    {
        oscillator.setFrequency (440.0 * std::pow (2.0, (std::clamp (midiNote, 0, 127) - 69) / 12.0));
        const auto newGain = std::isfinite (velocity) ? std::clamp (velocity, 0.0f, 1.0f) : 0.0f;
        targetGain = newGain;

        if (! envelope.isActive())
        {
            oscillator.reset();
            gain = newGain;
        }
        envelope.noteOn();
    }

    void noteOff() noexcept        { envelope.noteOff(); }
    bool isActive() const noexcept { return envelope.isActive(); }

    float nextSample() noexcept
    {
        if (! envelope.isActive())
            return 0.0f;
        gain += (targetGain - gain) * 0.01f; // smooths loudness changes on retrigger
        return oscillator.nextSample() * envelope.nextSample() * gain;
    }

private:
    Oscillator oscillator;
    Envelope envelope;
    float gain = 0.0f, targetGain = 0.0f;
};
}
