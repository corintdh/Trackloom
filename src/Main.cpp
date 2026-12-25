#include <JuceHeader.h>
#include <array>
#include <atomic>
#include <cmath>

namespace TrackloomColours
{
    constexpr juce::uint32 background = 0xff111116;
    constexpr juce::uint32 surface = 0xff1a1a22;
    constexpr juce::uint32 raised = 0xff22222d;
    constexpr juce::uint32 border = 0xff343442;
    constexpr juce::uint32 text = 0xfff4f2f8;
    constexpr juce::uint32 secondary = 0xffa7a3b3;
    constexpr juce::uint32 purple = 0xff8b5cf6;
    constexpr juce::uint32 purpleHover = 0xffa78bfa;
    constexpr juce::uint32 green = 0xff34d399;
    constexpr juce::uint32 warning = 0xfffbbf24;
}

class TrackloomLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    TrackloomLookAndFeel()
    {
        setColour (juce::ResizableWindow::backgroundColourId, juce::Colour (TrackloomColours::background));
        setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::text));
        setColour (juce::TextButton::buttonColourId, juce::Colour (TrackloomColours::raised));
        setColour (juce::TextButton::buttonOnColourId, juce::Colour (TrackloomColours::purple));
        setColour (juce::TextButton::textColourOffId, juce::Colour (TrackloomColours::text));
        setColour (juce::TextButton::textColourOnId, juce::Colour (TrackloomColours::text));
        setColour (juce::TextEditor::backgroundColourId, juce::Colour (TrackloomColours::raised));
        setColour (juce::TextEditor::textColourId, juce::Colour (TrackloomColours::text));
        setColour (juce::TextEditor::outlineColourId, juce::Colour (TrackloomColours::border));
        setColour (juce::Slider::textBoxTextColourId, juce::Colour (TrackloomColours::text));
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (TrackloomColours::raised));
        setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (TrackloomColours::border));
        setColour (juce::Slider::trackColourId, juce::Colour (TrackloomColours::purple));
        setColour (juce::Slider::thumbColourId, juce::Colour (TrackloomColours::purpleHover));
        setColour (juce::Slider::backgroundColourId, juce::Colour (TrackloomColours::border));
    }

    void drawButtonBackground (juce::Graphics& g, juce::Button& button,
                               const juce::Colour& backgroundColour,
                               bool isMouseOver, bool isButtonDown) override
    {
        auto bounds = button.getLocalBounds().toFloat().reduced (0.5f);
        auto colour = backgroundColour;

        if (isMouseOver)
            colour = colour.brighter (0.12f);
        if (isButtonDown)
            colour = colour.darker (0.12f);

        g.setColour (colour);
        g.fillRoundedRectangle (bounds, 7.0f);

        if (button.getToggleState())
        {
            g.setColour (juce::Colour (TrackloomColours::purple).withAlpha (0.28f));
            g.drawRoundedRectangle (bounds, 7.0f, 1.2f);
        }
    }
};

class TrackLane final : public juce::Component
{
public:
    explicit TrackLane (const juce::String& trackName)
    {
        nameLabel.setText (trackName, juce::dontSendNotification);
        nameLabel.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
        addAndMakeVisible (nameLabel);

        muteButton.setButtonText ("M");
        soloButton.setButtonText ("S");
        muteButton.setEnabled (false);
        soloButton.setEnabled (false);
        muteButton.setTooltip ("Mute control will be connected to the audio engine in a later milestone.");
        soloButton.setTooltip ("Solo control will be connected to the audio engine in a later milestone.");
        addAndMakeVisible (muteButton);
        addAndMakeVisible (soloButton);
    }

    void paint (juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour (juce::Colour (TrackloomColours::raised));
        g.fillRoundedRectangle (bounds, 6.0f);
        g.setColour (juce::Colour (TrackloomColours::border));
        g.drawRoundedRectangle (bounds.reduced (0.5f), 6.0f, 1.0f);

        auto lane = getLocalBounds().withTrimmedLeft (154).toFloat();
        g.saveState();
        g.reduceClipRegion (lane.toNearestInt());
        g.setColour (juce::Colour (TrackloomColours::border).withAlpha (0.55f));
        for (int x = 0; x < lane.getWidth(); x += 48)
            g.drawVerticalLine (154 + x, 0.0f, static_cast<float> (getHeight()));
        g.restoreState();

        g.setColour (juce::Colour (TrackloomColours::purple).withAlpha (0.12f));
        g.fillRoundedRectangle (getLocalBounds().withTrimmedLeft (160).toFloat().reduced (5.0f, 10.0f), 4.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (8, 5);
        nameLabel.setBounds (area.removeFromLeft (112));
        area.removeFromLeft (4);
        muteButton.setBounds (area.removeFromLeft (24).reduced (1));
        area.removeFromLeft (3);
        soloButton.setBounds (area.removeFromLeft (24).reduced (1));
    }

private:
    juce::Label nameLabel;
    juce::TextButton muteButton, soloButton;
};

class MixerStrip final : public juce::Component
{
public:
    explicit MixerStrip (const juce::String& channelName)
    {
        nameLabel.setText (channelName, juce::dontSendNotification);
        nameLabel.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        nameLabel.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (nameLabel);

        levelSlider.setSliderStyle (juce::Slider::LinearVertical);
        levelSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 48, 18);
        levelSlider.setRange (0.0, 1.0, 0.01);
        levelSlider.setValue (0.75);
        levelSlider.setEnabled (false);
        levelSlider.setTooltip ("Mixer faders are visual placeholders; routing and gain control are not implemented yet.");
        addAndMakeVisible (levelSlider);

        placeholderLabel.setText ("PREVIEW", juce::dontSendNotification);
        placeholderLabel.setFont (juce::Font (juce::FontOptions (8.5f)));
        placeholderLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
        placeholderLabel.setJustificationType (juce::Justification::centred);
        addAndMakeVisible (placeholderLabel);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (juce::Colour (TrackloomColours::raised));
        g.fillRoundedRectangle (getLocalBounds().toFloat(), 6.0f);
        g.setColour (juce::Colour (TrackloomColours::border));
        g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (0.5f), 6.0f, 1.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (5);
        nameLabel.setBounds (area.removeFromTop (20));
        placeholderLabel.setBounds (area.removeFromBottom (14));
        levelSlider.setBounds (area.reduced (5, 0));
    }

private:
    juce::Label nameLabel, placeholderLabel;
    juce::Slider levelSlider;
};

class MainComponent final : public juce::Component, private juce::AudioIODeviceCallback
{
public:
    MainComponent()
    {
        setLookAndFeel (&lookAndFeel);

        titleLabel.setText ("TRACKLOOM", juce::dontSendNotification);
        titleLabel.setFont (juce::Font (juce::FontOptions (19.0f, juce::Font::bold)));
        titleLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::text));
        addAndMakeVisible (titleLabel);

        projectLabel.setText ("UNTITLED PROJECT  •  STUDIO PREVIEW", juce::dontSendNotification);
        styleSecondaryLabel (projectLabel, 9.5f);
        addAndMakeVisible (projectLabel);

        audioStatusLabel.setText ("INITIALIZING AUDIO…", juce::dontSendNotification);
        audioStatusLabel.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
        audioStatusLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::warning));
        audioStatusLabel.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (audioStatusLabel);

        transportPreviewLabel.setText ("TRANSPORT  •  PREVIEW", juce::dontSendNotification);
        styleSecondaryLabel (transportPreviewLabel, 9.0f);
        addAndMakeVisible (transportPreviewLabel);

        playButton.setButtonText ("▶");
        stopButton.setButtonText ("■");
        recordButton.setButtonText ("●");
        for (auto* button : { &playButton, &stopButton, &recordButton })
        {
            button->setEnabled (false);
            button->setTooltip ("Project transport is a visual placeholder and is not connected yet.");
            addAndMakeVisible (*button);
        }
        recordButton.setColour (juce::TextButton::textColourOffId, juce::Colour (0xfffb7185));

        browserHeading.setText ("BROWSER", juce::dontSendNotification);
        styleSectionLabel (browserHeading);
        addAndMakeVisible (browserHeading);

        searchEditor.setTextToShowWhenEmpty ("Search instruments, samples…", juce::Colour (TrackloomColours::secondary));
        searchEditor.setFont (juce::Font (juce::FontOptions (11.0f)));
        addAndMakeVisible (searchEditor);

        for (auto* button : { &instrumentsButton, &samplesButton, &effectsButton })
        {
            button->setEnabled (false);
            addAndMakeVisible (*button);
        }
        instrumentsButton.setButtonText ("Instruments");
        samplesButton.setButtonText ("Samples");
        effectsButton.setButtonText ("Effects");
        instrumentsButton.setTooltip ("Instrument browser is planned; this navigation item is a placeholder.");
        samplesButton.setTooltip ("Sample browser is planned; this navigation item is a placeholder.");
        effectsButton.setTooltip ("Effects browser is planned; this navigation item is a placeholder.");

        browserHint.setText ("Your sounds and tools will appear here.", juce::dontSendNotification);
        styleSecondaryLabel (browserHint, 10.0f);
        browserHint.setJustificationType (juce::Justification::topLeft);
        addAndMakeVisible (browserHint);

        engineHeading.setText ("AUDIO ENGINE TEST", juce::dontSendNotification);
        styleSectionLabel (engineHeading);
        addAndMakeVisible (engineHeading);

        toneButton.setButtonText ("START TEST TONE");
        toneButton.setColour (juce::TextButton::buttonColourId, juce::Colour (TrackloomColours::purple));
        toneButton.onClick = [this]
        {
            const auto shouldPlay = ! isTonePlaying.load();
            isTonePlaying.store (shouldPlay);
            toneButton.setButtonText (shouldPlay ? "STOP TEST TONE" : "START TEST TONE");
            audioStatusLabel.setText (shouldPlay ? "TEST SIGNAL ACTIVE" : "AUDIO READY", juce::dontSendNotification);
        };
        addAndMakeVisible (toneButton);

        retryAudioButton.setButtonText ("RETRY");
        retryAudioButton.onClick = [this] { initializeAudioDevice(); };
        retryAudioButton.setTooltip ("Try initializing the selected audio device again.");
        addAndMakeVisible (retryAudioButton);

        frequencyLabel.setText ("FREQUENCY", juce::dontSendNotification);
        styleSecondaryLabel (frequencyLabel, 9.0f);
        addAndMakeVisible (frequencyLabel);
        frequencySlider.setSliderStyle (juce::Slider::LinearHorizontal);
        frequencySlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 54, 20);
        frequencySlider.setRange (55.0, 1200.0, 1.0);
        frequencySlider.setValue (440.0);
        frequencySlider.setTextValueSuffix (" Hz");
        frequencySlider.onValueChange = [this] { frequencyHz.store (frequencySlider.getValue()); };
        addAndMakeVisible (frequencySlider);

        levelLabel.setText ("OUTPUT", juce::dontSendNotification);
        styleSecondaryLabel (levelLabel, 9.0f);
        addAndMakeVisible (levelLabel);
        levelSlider.setSliderStyle (juce::Slider::LinearHorizontal);
        levelSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 54, 20);
        levelSlider.setRange (0.0, 1.0, 0.01);
        levelSlider.setValue (0.2);
        levelSlider.onValueChange = [this] { outputLevel.store (levelSlider.getValue()); };
        addAndMakeVisible (levelSlider);

        arrangementHeading.setText ("ARRANGEMENT", juce::dontSendNotification);
        styleSectionLabel (arrangementHeading);
        addAndMakeVisible (arrangementHeading);

        timelineLabel.setText ("BAR       1              2              3              4              5              6              7              8",
                               juce::dontSendNotification);
        styleSecondaryLabel (timelineLabel, 9.0f);
        addAndMakeVisible (timelineLabel);

        addAndMakeVisible (audioTrack);
        addAndMakeVisible (instrumentTrack);
        addAndMakeVisible (drumTrack);
        addAndMakeVisible (referenceTrack);

        mixerHeading.setText ("MIXER  •  VISUAL PREVIEW", juce::dontSendNotification);
        styleSectionLabel (mixerHeading);
        addAndMakeVisible (mixerHeading);
        addAndMakeVisible (audioMixer);
        addAndMakeVisible (instrumentMixer);
        addAndMakeVisible (drumMixer);
        addAndMakeVisible (masterMixer);

        infoLabel.setText ("The studio layout is taking shape. Track editing, project transport, instruments, and mixer routing are not connected yet.",
                           juce::dontSendNotification);
        styleSecondaryLabel (infoLabel, 9.5f);
        addAndMakeVisible (infoLabel);

        setSize (1180, 760);

        // Initialize directly so the device manager's error string can be shown in the UI.
        initializeAudioDevice();
    }

    ~MainComponent() override
    {
        isShuttingDown.store (true);
        isTonePlaying.store (false);
        deviceManager.removeAudioCallback (this);
        deviceManager.closeAudioDevice();
        setLookAndFeel (nullptr);
    }

    void audioDeviceIOCallback (const float* const*, int,
                                float* const* outputChannelData,
                                int numOutputChannels, int numSamples) override
    {
        processAudioBlock (outputChannelData, numOutputChannels, numSamples);
    }

    void audioDeviceIOCallbackWithContext (const float* const*, int,
                                           float* const* outputChannelData,
                                           int numOutputChannels, int numSamples,
                                           const juce::AudioIODeviceCallbackContext&) override
    {
        processAudioBlock (outputChannelData, numOutputChannels, numSamples);
    }

    void audioDeviceAboutToStart (juce::AudioIODevice* device) override
    {
        if (device == nullptr)
            return;

        currentSampleRate = device->getCurrentSampleRate();
        phase = 0.0;
        const auto message = "AUDIO READY  •  " + juce::String (currentSampleRate, 0) + " HZ";
        juce::Component::SafePointer<MainComponent> safeThis (this);
        juce::MessageManager::callAsync ([safeThis, message]
        {
            if (safeThis != nullptr && ! safeThis->isShuttingDown.load())
            {
                safeThis->audioReady.store (true);
                safeThis->audioStatusLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::green));
                safeThis->audioStatusLabel.setText (message, juce::dontSendNotification);
            }
        });
    }

    void audioDeviceStopped() override
    {
        juce::Component::SafePointer<MainComponent> safeThis (this);
        juce::MessageManager::callAsync ([safeThis]
        {
            if (safeThis != nullptr && ! safeThis->isShuttingDown.load())
            {
                safeThis->audioReady.store (false);
                safeThis->isTonePlaying.store (false);
                safeThis->toneButton.setButtonText ("START TEST TONE");
                safeThis->audioStatusLabel.setText ("AUDIO DEVICE STOPPED", juce::dontSendNotification);
            }
        });
    }

    void audioDeviceError (const juce::String& errorMessage) override
    {
        showAudioErrorAsync (errorMessage);
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colour (TrackloomColours::background));
        drawPanel (g, headerBounds);
        drawPanel (g, browserBounds);
        drawPanel (g, arrangementBounds);
        drawPanel (g, mixerBounds);

        g.setColour (juce::Colour (TrackloomColours::purple));
        auto headerAccent = headerBounds;
        g.fillRoundedRectangle (headerAccent.removeFromLeft (4).toFloat(), 2.0f);

        if (! arrangementBounds.isEmpty())
        {
            auto grid = arrangementBounds.withTrimmedLeft (164).withTrimmedTop (62).withTrimmedBottom (12);
            g.setColour (juce::Colour (TrackloomColours::border).withAlpha (0.42f));
            for (int x = grid.getX(); x < grid.getRight(); x += 48)
                g.drawVerticalLine (x, static_cast<float> (grid.getY()), static_cast<float> (grid.getBottom()));
        }
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (16);
        headerBounds = area.removeFromTop (56);
        area.removeFromTop (10);

        mixerBounds = area.removeFromBottom (174);
        area.removeFromBottom (10);

        const auto browserWidth = juce::jlimit (190, 230, area.getWidth() / 5);
        browserBounds = area.removeFromLeft (browserWidth);
        area.removeFromLeft (10);
        arrangementBounds = area;

        auto header = headerBounds.reduced (14, 7);
        titleLabel.setBounds (header.removeFromLeft (150));
        projectLabel.setBounds (header.removeFromLeft (260));
        audioStatusLabel.setBounds (header.removeFromRight (190));
        auto transport = header.removeFromRight (150);
        transportPreviewLabel.setBounds (transport.removeFromTop (14));
        playButton.setBounds (transport.removeFromLeft (38).reduced (2));
        stopButton.setBounds (transport.removeFromLeft (38).reduced (2));
        recordButton.setBounds (transport.removeFromLeft (38).reduced (2));

        auto browser = browserBounds.reduced (12);
        browserHeading.setBounds (browser.removeFromTop (20));
        browser.removeFromTop (8);
        searchEditor.setBounds (browser.removeFromTop (28));
        browser.removeFromTop (8);
        instrumentsButton.setBounds (browser.removeFromTop (27));
        browser.removeFromTop (4);
        samplesButton.setBounds (browser.removeFromTop (27));
        browser.removeFromTop (4);
        effectsButton.setBounds (browser.removeFromTop (27));
        browser.removeFromTop (12);
        browserHint.setBounds (browser.removeFromTop (38));
        browser.removeFromTop (10);
        engineHeading.setBounds (browser.removeFromTop (18));
        browser.removeFromTop (6);
        auto audioButtons = browser.removeFromTop (32);
        toneButton.setBounds (audioButtons.removeFromLeft (browser.getWidth() - 78));
        audioButtons.removeFromLeft (5);
        retryAudioButton.setBounds (audioButtons);
        browser.removeFromTop (8);
        frequencyLabel.setBounds (browser.removeFromTop (15));
        frequencySlider.setBounds (browser.removeFromTop (26));
        levelLabel.setBounds (browser.removeFromTop (15));
        levelSlider.setBounds (browser.removeFromTop (26));

        auto arrangement = arrangementBounds.reduced (12);
        arrangementHeading.setBounds (arrangement.removeFromTop (20));
        arrangement.removeFromTop (8);
        timelineLabel.setBounds (arrangement.removeFromTop (22));
        arrangement.removeFromTop (8);
        const auto laneHeight = 58;
        const auto laneGap = 8;
        audioTrack.setBounds (arrangement.removeFromTop (laneHeight));
        arrangement.removeFromTop (laneGap);
        instrumentTrack.setBounds (arrangement.removeFromTop (laneHeight));
        arrangement.removeFromTop (laneGap);
        drumTrack.setBounds (arrangement.removeFromTop (laneHeight));
        arrangement.removeFromTop (laneGap);
        referenceTrack.setBounds (arrangement.removeFromTop (laneHeight));

        auto mixer = mixerBounds.reduced (12);
        mixerHeading.setBounds (mixer.removeFromTop (18));
        mixer.removeFromTop (8);
        infoLabel.setBounds (mixer.removeFromBottom (16));
        mixer.removeFromBottom (6);
        const auto stripWidth = 86;
        audioMixer.setBounds (mixer.removeFromLeft (stripWidth));
        mixer.removeFromLeft (8);
        instrumentMixer.setBounds (mixer.removeFromLeft (stripWidth));
        mixer.removeFromLeft (8);
        drumMixer.setBounds (mixer.removeFromLeft (stripWidth));
        mixer.removeFromLeft (8);
        masterMixer.setBounds (mixer.removeFromLeft (stripWidth));
    }

private:
    void initializeAudioDevice()
    {
        deviceManager.removeAudioCallback (this);
        audioReady.store (false);
        isTonePlaying.store (false);
        toneButton.setButtonText ("START TEST TONE");
        audioStatusLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::warning));
        audioStatusLabel.setText ("INITIALIZING AUDIO…", juce::dontSendNotification);

        const auto error = deviceManager.initialise (0, 2, nullptr, true);
        if (error.isNotEmpty())
        {
            showAudioError (error);
            return;
        }

        auto* device = deviceManager.getCurrentAudioDevice();
        if (device == nullptr)
        {
            showAudioError ("No audio output device is available. Connect or enable an audio device, then try again.");
            return;
        }

        deviceManager.addAudioCallback (this);
        audioReady.store (true);
        currentSampleRate = device->getCurrentSampleRate();
        audioStatusLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::green));
        audioStatusLabel.setText ("AUDIO READY  •  " + juce::String (currentSampleRate, 0) + " HZ",
                                  juce::dontSendNotification);
        infoLabel.setText ("The studio layout is taking shape. The test tone is ready; project transport, track editing, and mixer routing are still previews.",
                           juce::dontSendNotification);
    }

    void showAudioError (const juce::String& errorMessage)
    {
        audioReady.store (false);
        isTonePlaying.store (false);
        toneButton.setButtonText ("START TEST TONE");
        audioStatusLabel.setColour (juce::Label::textColourId, juce::Colour (0xfffb7185));
        audioStatusLabel.setText ("AUDIO DEVICE ERROR", juce::dontSendNotification);
        audioStatusLabel.setTooltip (errorMessage);
        infoLabel.setText ("Trackloom couldn't start the audio device: " + errorMessage,
                           juce::dontSendNotification);
    }

    void showAudioErrorAsync (const juce::String& errorMessage)
    {
        juce::Component::SafePointer<MainComponent> safeThis (this);
        juce::MessageManager::callAsync ([safeThis, errorMessage]
        {
            if (safeThis != nullptr && ! safeThis->isShuttingDown.load())
                safeThis->showAudioError (errorMessage);
        });
    }

    void processAudioBlock (float* const* outputChannelData, int numOutputChannels, int numSamples) noexcept
    {
        const auto shouldPlay = isTonePlaying.load() && audioReady.load() && currentSampleRate > 0.0;
        const auto frequency = frequencyHz.load();
        const auto amplitude = shouldPlay ? outputLevel.load() * 0.18 : 0.0;
        const auto phaseIncrement = juce::MathConstants<double>::twoPi * frequency / currentSampleRate;

        for (int sample = 0; sample < numSamples; ++sample)
        {
            const auto value = shouldPlay ? static_cast<float> (std::sin (phase) * amplitude) : 0.0f;
            if (shouldPlay)
            {
                phase += phaseIncrement;
                if (phase >= juce::MathConstants<double>::twoPi)
                    phase -= juce::MathConstants<double>::twoPi;
            }

            for (int channel = 0; channel < numOutputChannels; ++channel)
                if (outputChannelData[channel] != nullptr)
                    outputChannelData[channel][sample] = value;
        }
    }

    static void drawPanel (juce::Graphics& g, juce::Rectangle<int> bounds)
    {
        if (bounds.isEmpty())
            return;

        g.setColour (juce::Colour (TrackloomColours::surface));
        g.fillRoundedRectangle (bounds.toFloat(), 9.0f);
        g.setColour (juce::Colour (TrackloomColours::border));
        g.drawRoundedRectangle (bounds.toFloat().reduced (0.5f), 9.0f, 1.0f);
    }

    void styleSectionLabel (juce::Label& label)
    {
        label.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
        label.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
    }

    void styleSecondaryLabel (juce::Label& label, float fontSize)
    {
        label.setFont (juce::Font (juce::FontOptions (fontSize)));
        label.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
    }

    TrackloomLookAndFeel lookAndFeel;

    juce::Label titleLabel, projectLabel, audioStatusLabel, transportPreviewLabel;
    juce::TextButton playButton, stopButton, recordButton;

    juce::Label browserHeading, browserHint, engineHeading;
    juce::TextEditor searchEditor;
    juce::TextButton instrumentsButton, samplesButton, effectsButton, toneButton, retryAudioButton;
    juce::Label frequencyLabel, levelLabel;
    juce::Slider frequencySlider, levelSlider;

    juce::Label arrangementHeading, timelineLabel;
    TrackLane audioTrack { "Audio 1" };
    TrackLane instrumentTrack { "Instrument 1" };
    TrackLane drumTrack { "Drums" };
    TrackLane referenceTrack { "Reference" };

    juce::Label mixerHeading, infoLabel;
    MixerStrip audioMixer { "AUDIO 1" };
    MixerStrip instrumentMixer { "INSTRUMENT" };
    MixerStrip drumMixer { "DRUMS" };
    MixerStrip masterMixer { "MASTER" };

    juce::Rectangle<int> headerBounds, browserBounds, arrangementBounds, mixerBounds;
    juce::AudioDeviceManager deviceManager;
    std::atomic<bool> audioReady { false };
    std::atomic<bool> isTonePlaying { false };
    std::atomic<bool> isShuttingDown { false };
    std::atomic<double> frequencyHz { 440.0 };
    std::atomic<double> outputLevel { 0.2 };
    double currentSampleRate = 44100.0;
    double phase = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

class TrackloomApplication final : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return "Trackloom"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    bool moreThanOneInstanceAllowed() override { return true; }

    void initialise (const juce::String&) override
    {
        mainWindow = std::make_unique<MainWindow> (getApplicationName());
    }

    void shutdown() override
    {
        mainWindow.reset();
    }

private:
    class MainWindow final : public juce::DocumentWindow
    {
    public:
        explicit MainWindow (juce::String name)
            : DocumentWindow (name, juce::Colour (TrackloomColours::background),
                              juce::DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent(), true);
            centreWithSize (1180, 760);
            setResizable (true, true);
            setVisible (true);
        }

        void closeButtonPressed() override
        {
            juce::JUCEApplication::getInstance()->systemRequestedQuit();
        }
    };

    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION (TrackloomApplication)
