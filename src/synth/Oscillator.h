#pragma once
#include <algorithm>
#include <cmath>

namespace trackloom::synth
{
enum class Waveform { sine, square, sawtooth };

// One tone generator. No memory allocation, locks or file access,
// so it is safe to use inside the audio callback.
// Not thread-safe: call every method from the same (audio) thread.
class Oscillator
{
public:
    void prepare (double newSampleRate) noexcept
    {
        if (std::isfinite (newSampleRate) && newSampleRate > 0.0)
            sampleRate = newSampleRate;
        setFrequency (frequency);
        reset();
    }

    void reset() noexcept                        { phase = 0.0; }
    void setWaveform (Waveform newWave) noexcept { waveform = newWave; }

    void setFrequency (double hz) noexcept
    {
        if (! std::isfinite (hz))
            return;
        // Stay safely below half the sample rate (the highest pitch digital audio can hold).
        frequency = std::clamp (hz, 0.0, sampleRate * 0.45);
        step = frequency / sampleRate;
    }

    // Returns the next sample, roughly between -1 and +1.
    float nextSample() noexcept
    {
        constexpr double twoPi = 6.283185307179586;
        double value = 0.0;

        switch (waveform)
        {
            case Waveform::sine:
                value = std::sin (twoPi * phase);
                break;
            case Waveform::sawtooth:
                value = 2.0 * phase - 1.0 - polyBlep (phase);
                break;
            case Waveform::square:
                value = (phase < 0.5 ? 1.0 : -1.0)
                        + polyBlep (phase)
                        - polyBlep (phase < 0.5 ? phase + 0.5 : phase - 0.5);
                break;
        }

        phase += step;
        if (phase >= 1.0)
            phase -= 1.0;

        return static_cast<float> (value);
    }

private:
    // Rounds off a sharp jump to reduce aliasing (false tones).
    double polyBlep (double t) const noexcept
    {
        if (step <= 0.0)
            return 0.0;
        if (t < step)
        {
            const auto x = t / step;
            return x + x - x * x - 1.0;
        }
        if (t > 1.0 - step)
        {
            const auto x = (t - 1.0) / step;
            return x * x + x + x + 1.0;
        }
        return 0.0;
    }

    Waveform waveform = Waveform::sine;
    double sampleRate = 44100.0;
    double frequency = 440.0;
    double step = 440.0 / 44100.0; // fraction of one wave cycle per sample
    double phase = 0.0;            // position within the cycle, 0 to 1
};
}
