#pragma once
#include <algorithm>
#include <cmath>

namespace trackloom::synth
{
// Shapes a note's loudness: Attack, Decay, Sustain, Release.
class Envelope
{
public:
    struct Settings
    {
        double attackSeconds  = 0.01;
        double decaySeconds   = 0.10;
        double sustainLevel   = 0.80; // 0 to 1
        double releaseSeconds = 0.20;
    };

    void prepare (double newSampleRate) noexcept
    {
        if (std::isfinite (newSampleRate) && newSampleRate > 0.0)
            sampleRate = newSampleRate;
        reset();
    }

    void setSettings (const Settings& s) noexcept
    {
        settings.attackSeconds  = safeTime (s.attackSeconds);
        settings.decaySeconds   = safeTime (s.decaySeconds);
        settings.releaseSeconds = safeTime (s.releaseSeconds);
        settings.sustainLevel   = std::isfinite (s.sustainLevel)
                                      ? std::clamp (s.sustainLevel, 0.0, 1.0) : 0.8;
    }

    void reset() noexcept          { stage = Stage::idle; level = 0.0; releaseStep = 0.0; }
    bool isActive() const noexcept { return stage != Stage::idle; }

    // Rises from the current level, so restarting a note does not jump.
    void noteOn() noexcept         { stage = Stage::attack; }

    void noteOff() noexcept
    {
        // A note that is already releasing must keep its original release slope.
        if (stage == Stage::idle || stage == Stage::release)
            return;
        releaseStep = level / (settings.releaseSeconds * sampleRate);
        stage = Stage::release;
    }

    float nextSample() noexcept
    {
        switch (stage)
        {
            case Stage::idle:
                break;
            case Stage::attack:
                level += 1.0 / (settings.attackSeconds * sampleRate);
                if (level >= 1.0) { level = 1.0; stage = Stage::decay; }
                break;
            case Stage::decay:
                if (settings.sustainLevel > level)
                {
                    // A raised sustain target is approached gradually, not jumped to.
                    level += std::min (settings.sustainLevel - level,
                                       1.0 / (0.005 * sampleRate));
                    if (level >= settings.sustainLevel)
                    {
                        level = settings.sustainLevel;
                        stage = Stage::sustain;
                    }
                }
                else
                {
                    level -= (1.0 - settings.sustainLevel) / (settings.decaySeconds * sampleRate);
                    if (level <= settings.sustainLevel)
                    {
                        level = settings.sustainLevel;
                        stage = Stage::sustain;
                    }
                }
                break;
            case Stage::sustain:
                // Glide if the sustain setting changes while a note is held.
                level += std::clamp (settings.sustainLevel - level,
                                     -1.0 / (0.005 * sampleRate), 1.0 / (0.005 * sampleRate));
                break;
            case Stage::release:
                level -= releaseStep;
                if (level <= 0.0 || releaseStep <= 0.0) { level = 0.0; stage = Stage::idle; }
                break;
        }
        return static_cast<float> (level);
    }

private:
    enum class Stage { idle, attack, decay, sustain, release };

    // At least 2 ms, so fades never become clicks.
    static double safeTime (double seconds) noexcept
    {
        return std::isfinite (seconds) ? std::clamp (seconds, 0.002, 30.0) : 0.01;
    }

    Settings settings;
    Stage stage = Stage::idle;
    double sampleRate = 44100.0;
    double level = 0.0;
    double releaseStep = 0.0;
};
}
