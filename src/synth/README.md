# Trackloom synth

Plain C++20 with no JUCE or other dependencies. Header-only, not yet connected to the app.

- `Oscillator.h`: sine, square and sawtooth (PolyBLEP smoothing)
- `Envelope.h`: attack, decay, sustain, release
- `SynthVoice.h`: one note (oscillator, envelope, level)
- `tests/SynthTests.cpp`: tests and WAV sample renderer

Call everything from the audio thread. Pass UI changes across with atomics or a queue.
Not included yet: playing several notes at once, filters, pitch glide.
