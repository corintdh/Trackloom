#include <JuceHeader.h>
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

class MainComponent final : public juce::AudioAppComponent
{
public:
    MainComponent()
    {
        setLookAndFeel (&lookAndFeel);

        titleLabel.setText ("TRACKLOOM", juce::dontSendNotification);
        titleLabel.setFont (juce::Font (juce::FontOptions (22.0f, juce::Font::bold)));
        titleLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::text));
        addAndMakeVisible (titleLabel);

        subtitleLabel.setText ("FIRST SOUND  /  AUDIO ENGINE TEST", juce::dontSendNotification);
        subtitleLabel.setFont (juce::Font (juce::FontOptions (10.5f)));
        subtitleLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
        addAndMakeVisible (subtitleLabel);

        statusLabel.setText ("AUDIO READY", juce::dontSendNotification);
        statusLabel.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        statusLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::purpleHover));
        statusLabel.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (statusLabel);

        startButton.setButtonText ("START TONE");
        startButton.setColour (juce::TextButton::buttonColourId, juce::Colour (TrackloomColours::purple));
        startButton.onClick = [this]
        {
            const auto shouldPlay = ! isTonePlaying.load();
            isTonePlaying.store (shouldPlay);
            startButton.setButtonText (shouldPlay ? "STOP TONE" : "START TONE");
            startButton.setToggleState (shouldPlay, juce::dontSendNotification);
            statusLabel.setText (shouldPlay ? "SIGNAL ACTIVE" : "AUDIO READY", juce::dontSendNotification);
        };
        addAndMakeVisible (startButton);

        frequencyLabel.setText ("FREQUENCY", juce::dontSendNotification);
        styleSectionLabel (frequencyLabel);
        addAndMakeVisible (frequencyLabel);

        frequencySlider.setSliderStyle (juce::Slider::LinearHorizontal);
        frequencySlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 90, 28);
        frequencySlider.setRange (55.0, 1200.0, 1.0);
        frequencySlider.setValue (440.0);
        frequencySlider.setTextValueSuffix (" Hz");
        frequencySlider.onValueChange = [this] { frequencyHz.store (frequencySlider.getValue()); };
        addAndMakeVisible (frequencySlider);

        volumeLabel.setText ("OUTPUT LEVEL", juce::dontSendNotification);
        styleSectionLabel (volumeLabel);
        addAndMakeVisible (volumeLabel);

        volumeSlider.setSliderStyle (juce::Slider::LinearHorizontal);
        volumeSlider.setTextBoxStyle (juce::Slider::TextBoxRight, false, 90, 28);
        volumeSlider.setRange (0.0, 1.0, 0.01);
        volumeSlider.setValue (0.2);
        volumeSlider.onValueChange = [this] { outputLevel.store (volumeSlider.getValue()); };
        addAndMakeVisible (volumeSlider);

        infoLabel.setText ("A simple sine oscillator to verify that Trackloom can talk to your audio device.",
                           juce::dontSendNotification);
        infoLabel.setFont (juce::Font (juce::FontOptions (12.0f)));
        infoLabel.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
        infoLabel.setJustificationType (juce::Justification::centredLeft);
        addAndMakeVisible (infoLabel);

        setSize (760, 520);
        setAudioChannels (0, 2);
    }

    ~MainComponent() override
    {
        shutdownAudio();
        setLookAndFeel (nullptr);
    }

    void prepareToPlay (int, double sampleRate) override
    {
        currentSampleRate = sampleRate;
        phase = 0.0;
    }

    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override
    {
        auto* output = bufferToFill.buffer;
        if (output == nullptr)
            return;

        const auto startSample = bufferToFill.startSample;
        const auto numSamples = bufferToFill.numSamples;
        output->clear (startSample, numSamples);

        if (! isTonePlaying.load() || currentSampleRate <= 0.0)
            return;

        const auto frequency = frequencyHz.load();
        const auto amplitude = outputLevel.load() * 0.18;
        const auto phaseIncrement = juce::MathConstants<double>::twoPi * frequency / currentSampleRate;

        for (int sample = 0; sample < numSamples; ++sample)
        {
            const auto value = static_cast<float> (std::sin (phase) * amplitude);
            phase += phaseIncrement;
            if (phase >= juce::MathConstants<double>::twoPi)
                phase -= juce::MathConstants<double>::twoPi;

            for (int channel = 0; channel < output->getNumChannels(); ++channel)
                output->setSample (channel, startSample + sample, value);
        }
    }

    void releaseResources() override {}

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colour (TrackloomColours::background));

        auto area = getLocalBounds().reduced (28);
        auto header = area.removeFromTop (74);
        auto content = area;
        content.removeFromTop (18);

        g.setColour (juce::Colour (TrackloomColours::surface));
        g.fillRoundedRectangle (header.toFloat(), 12.0f);
        g.fillRoundedRectangle (content.toFloat(), 12.0f);

        g.setColour (juce::Colour (TrackloomColours::border));
        g.drawRoundedRectangle (header.toFloat(), 12.0f, 1.0f);
        g.drawRoundedRectangle (content.toFloat(), 12.0f, 1.0f);

        g.setColour (juce::Colour (TrackloomColours::purple));
        g.fillRoundedRectangle (header.removeFromLeft (4).toFloat(), 2.0f);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (48);
        auto header = area.removeFromTop (74).reduced (18, 12);

        titleLabel.setBounds (header.removeFromTop (29));
        subtitleLabel.setBounds (header.removeFromTop (18));
        statusLabel.setBounds (getWidth() - 220, 50, 150, 24);

        area.removeFromTop (42);
        auto controls = area.reduced (22, 18);

        frequencyLabel.setBounds (controls.removeFromTop (22));
        controls.removeFromTop (8);
        frequencySlider.setBounds (controls.removeFromTop (42));
        controls.removeFromTop (16);

        volumeLabel.setBounds (controls.removeFromTop (22));
        controls.removeFromTop (8);
        volumeSlider.setBounds (controls.removeFromTop (42));
        controls.removeFromTop (18);

        startButton.setBounds (controls.removeFromTop (42).withWidth (160));
        controls.removeFromTop (12);
        infoLabel.setBounds (controls.removeFromTop (36));
    }

private:
    void styleSectionLabel (juce::Label& label)
    {
        label.setFont (juce::Font (juce::FontOptions (10.5f, juce::Font::bold)));
        label.setColour (juce::Label::textColourId, juce::Colour (TrackloomColours::secondary));
    }

    TrackloomLookAndFeel lookAndFeel;
    juce::Label titleLabel, subtitleLabel, statusLabel, frequencyLabel, volumeLabel, infoLabel;
    juce::TextButton startButton;
    juce::Slider frequencySlider, volumeSlider;
    std::atomic<bool> isTonePlaying { false };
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
            centreWithSize (760, 520);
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
