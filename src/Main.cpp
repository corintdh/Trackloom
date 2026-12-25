#include "Studio.h"

class TrackloomApplication final : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override { return "Trackloom"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }

    void initialise (const juce::String& commandLine) override
    {
        auto& look = juce::LookAndFeel::getDefaultLookAndFeel();
        look.setColour (juce::TextButton::buttonColourId, ui::raised);
        look.setColour (juce::TextButton::buttonOnColourId, ui::purple);
        look.setColour (juce::Slider::trackColourId, ui::purple);
        look.setColour (juce::Slider::thumbColourId, ui::purple.brighter());
        look.setColour (juce::Slider::backgroundColourId, ui::border);
        look.setColour (juce::TextEditor::backgroundColourId, ui::raised);
        look.setColour (juce::Label::textColourId, ui::text);

        window = std::make_unique<Window>();
        const auto path = commandLine.unquoted();
        if (juce::File::isAbsolutePath (path))
            window->app->openFile (juce::File (path));
    }

    void systemRequestedQuit() override
    {
        if (window != nullptr) window->app->confirmDiscard ([this] { quit(); });
        else quit();
    }

    void shutdown() override { window.reset(); }

private:
    struct Window final : juce::DocumentWindow
    {
        Window() : DocumentWindow ("Trackloom", ui::background, allButtons)
        {
            setUsingNativeTitleBar (true);
            app = new ui::App();
            setContentOwned (app, true);
            setResizable (true, true);
            setResizeLimits (900, 600, 10000, 10000);
            centreWithSize (getWidth(), getHeight());
            setVisible (true);
        }
        void closeButtonPressed() override { juce::JUCEApplication::getInstance()->systemRequestedQuit(); }
        ui::App* app = nullptr;
    };

    std::unique_ptr<Window> window;
};

START_JUCE_APPLICATION (TrackloomApplication)
