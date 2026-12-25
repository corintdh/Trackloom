#pragma once
#include "Project.h"
#include <atomic>

namespace ui
{
const juce::Colour background (0xff111116), surface (0xff1a1a22), raised (0xff22222d),
                   border (0xff343442), text (0xfff4f2f8), dim (0xffa7a3b3), purple (0xff8b5cf6);

inline void label (juce::Graphics& g, const juce::String& s, juce::Rectangle<int> r, float size = 12.0f,
                   juce::Colour c = dim, juce::Justification j = juce::Justification::centredLeft)
{
    g.setColour (c);
    g.setFont (juce::FontOptions (size));
    g.drawText (s, r, j);
}

// Name, mute, solo and volume, all bound directly to the track's saved data.
struct TrackControls : juce::Component
{
    TrackControls (juce::ValueTree t, bool isStrip) : track (t), strip (isStrip)
    {
        name.getTextValue().referTo (t.getPropertyAsValue ("name", nullptr));
        name.setEditable (false, true);
        volume.setSliderStyle (strip ? juce::Slider::LinearVertical : juce::Slider::LinearHorizontal);
        volume.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        volume.setRange (0.0, 1.0);
        volume.getValueObject().referTo (t.getPropertyAsValue ("volume", nullptr));
        for (auto* b : { &mute, &solo })
        {
            b->setClickingTogglesState (true);
            addAndMakeVisible (b);
        }
        mute.getToggleStateValue().referTo (t.getPropertyAsValue ("mute", nullptr));
        solo.getToggleStateValue().referTo (t.getPropertyAsValue ("solo", nullptr));
        remove.onClick = [this] { auto copy = track; copy.getParent().removeChild (copy, nullptr); };
        addAndMakeVisible (name);
        addAndMakeVisible (volume);
        if (! strip) addAndMakeVisible (remove);
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (raised);
        if (strip) return;
        label (g, track["type"].toString(), { 8, 26, 90, 18 }, 11.0f);
        g.setColour (border);
        for (int x = 240; x < getWidth(); x += 64) g.drawVerticalLine (x, 0.0f, (float) getHeight());
    }

    void resized() override
    {
        if (strip)
        {
            auto r = getLocalBounds().reduced (4);
            name.setBounds (r.removeFromTop (20));
            auto buttons = r.removeFromBottom (22);
            mute.setBounds (buttons.removeFromLeft (buttons.getWidth() / 2).reduced (1));
            solo.setBounds (buttons.reduced (1));
            volume.setBounds (r);
            return;
        }
        name.setBounds (4, 4, 150, 22);
        mute.setBounds (158, 5, 24, 22);
        solo.setBounds (184, 5, 24, 22);
        remove.setBounds (212, 5, 24, 22);
        volume.setBounds (100, 30, 136, 20);
    }

    juce::ValueTree track;
    bool strip;
    juce::Label name;
    juce::Slider volume;
    juce::TextButton mute { "M" }, solo { "S" }, remove { "x" };
};

struct Ruler : juce::Component
{
    void paint (juce::Graphics& g) override
    {
        label (g, "TRACKS", { 8, 0, 100, getHeight() });
        for (int x = 240, bar = 1; x < getWidth(); x += 64, ++bar)
            label (g, juce::String (bar), { x + 4, 0, 40, getHeight() });
    }
};

struct PianoRoll : juce::Component
{
    void paint (juce::Graphics& g) override
    {
        const int row = juce::jmax (8, getHeight() / 12);
        for (int i = 0; i < 12; ++i)
        {
            const bool black = i == 1 || i == 3 || i == 5 || i == 8 || i == 10;
            g.setColour (black ? background : text);
            g.fillRect (0, i * row, 56, row - 1);
            g.setColour (black ? surface : raised);
            g.fillRect (58, i * row, getWidth() - 58, row - 1);
        }
        label (g, "Preview only: note editing is not built yet", getLocalBounds(), 13.0f, text, juce::Justification::centred);
    }
};

struct Mixer : juce::Component
{
    juce::OwnedArray<TrackControls> strips;
    void resized() override
    {
        for (int i = 0; i < strips.size(); ++i) strips[i]->setBounds (8 + i * 86, 6, 80, getHeight() - 12);
    }
};

struct Browser : juce::Component
{
    void paint (juce::Graphics& g) override
    {
        g.fillAll (surface);
        int y = 8;
        for (auto* s : { "BROWSER (placeholder)", "Instruments", "Samples", "Effects" })
            label (g, s, { 12, y, getWidth() - 24, 24 }), y += 30;
    }
};

// Built-in test tone, so the audio device can still be checked.
struct Tone : juce::AudioSource
{
    std::atomic<bool> on { false };
    double rate = 44100.0, phase = 0.0;
    void prepareToPlay (int, double r) override { rate = r; }
    void releaseResources() override {}
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& info) override
    {
        info.clearActiveBufferRegion();
        if (! on.load()) return;
        for (int i = 0; i < info.numSamples; ++i)
        {
            const auto v = 0.04f * (float) std::sin (phase);
            phase = std::fmod (phase + juce::MathConstants<double>::twoPi * 440.0 / rate, juce::MathConstants<double>::twoPi);
            for (int c = 0; c < info.buffer->getNumChannels(); ++c) info.buffer->setSample (c, info.startSample + i, v);
        }
    }
};

class App : public juce::Component, private juce::ValueTree::Listener, private juce::AsyncUpdater, private juce::Timer
{
public:
    App()
    {
        juce::PropertiesFile::Options o;
        o.applicationName = "Trackloom";
        o.filenameSuffix = ".settings";
        o.osxLibrarySubFolder = "Application Support";
        settings.setStorageParameters (o);
        recent.restoreFromString (settings.getUserSettings()->getValue ("recent"));

        newName.setText ("My Song");
        start.setColour (juce::TextButton::buttonColourId, purple);
        start.onClick = [this] { confirmDiscard ([this] { show (project::create (newName.getText().trim().isEmpty() ? "Untitled" : newName.getText().trim()), {}); }); };
        open.onClick = [this] { confirmDiscard ([this] { chooseOpen(); }); };
        for (int i = 0; i < 5; ++i)
            recentButtons[i].onClick = [this, i] { confirmDiscard ([this, i] { openFile (recent.getFile (i)); }); };
        home.onClick = [this] { confirmDiscard ([this] { dirty = false; showHome(); }); };
        save.onClick = [this] { saveProject (false, {}); };
        saveAs.onClick = [this] { saveProject (true, {}); };
        add.onClick = [this]
        {
            juce::PopupMenu m;
            m.addItem (1, "Instrument track");
            m.addItem (2, "MIDI track");
            m.addItem (3, "Audio track");
            m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (add), [this] (int id)
            {
                if (id == 0) return;
                const juce::String type = id == 1 ? "Instrument" : id == 2 ? "MIDI" : "Audio";
                data.appendChild (project::makeTrack (type + " " + juce::String (data.getNumChildren() + 1), type), nullptr);
            });
        };
        tone.setClickingTogglesState (true);
        tone.onClick = [this] { source.on = tone.getToggleState(); };
        tempo.setSliderStyle (juce::Slider::IncDecButtons);
        tempo.setRange (20.0, 300.0, 1.0);
        tempo.setTextValueSuffix (" BPM");
        title.setEditable (false, true);
        tracks.setViewedComponent (&trackList, false);
        tabs.addTab ("Mixer", surface, &mixer, false);
        tabs.addTab ("Piano Roll", surface, &roll, false);
        browser.setSize (170, 100);
        tabs.setSize (100, 210);
        browser.addAndMakeVisible (browserEdge);
        tabs.addAndMakeVisible (tabsEdge);

        for (auto* c : homeItems()) addChildComponent (c);
        for (auto* c : studioItems()) addChildComponent (c);
        audioError = devices.initialiseWithDefaultDevices (0, 2);
        player.setSource (&source);
        devices.addAudioCallback (&player);
        startTimer (500);
        setWantsKeyboardFocus (true);
        setSize (1100, 700);
        showHome();
    }

    ~App() override
    {
        devices.removeAudioCallback (&player);
        player.setSource (nullptr);
    }

    void openFile (const juce::File& f)
    {
        auto loaded = project::load (f);
        if (loaded.isValid()) { show (loaded, f); remember(); }
        else juce::NativeMessageBox::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "Can't open project", f.getFullPathName());
    }

    // Runs "next" straight away, or after asking about unsaved changes.
    void confirmDiscard (std::function<void()> next)
    {
        if (! dirty) { next(); return; }
        juce::AlertWindow::showYesNoCancelBox (juce::MessageBoxIconType::QuestionIcon, "Unsaved changes",
            "Save your project first?", "Save", "Don't save", "Cancel", this,
            juce::ModalCallbackFunction::create ([this, next] (int r)
            {
                if (r == 1) saveProject (false, next);
                else if (r == 2) next();
            }));
    }

    bool keyPressed (const juce::KeyPress& k) override
    {
        if (! inStudio || ! k.getModifiers().isCommandDown() || (k.getKeyCode() != 'S' && k.getKeyCode() != 's')) return false;
        saveProject (k.getModifiers().isShiftDown(), {});
        return true;
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (background);
        if (inStudio)
        {
            label (g, status, { 12, getHeight() - 22, getWidth() - 24, 20 }, 11.0f);
            return;
        }
        const int x = getWidth() / 2 - 260;
        label (g, "TRACKLOOM", { x, 50, 520, 50 }, 40.0f, text);
        g.setColour (purple);
        g.fillRect (x, 104, 90, 4);
        label (g, "Project name", { x, 130, 200, 20 });
        label (g, recent.getNumFiles() > 0 ? "RECENT PROJECTS" : "RECENT PROJECTS: none yet", { x, 250, 520, 24 });
    }

    void resized() override
    {
        const int x = getWidth() / 2 - 260;
        newName.setBounds (x, 152, 520, 32);
        start.setBounds (x, 194, 340, 42);
        open.setBounds (x + 350, 194, 170, 42);
        for (int i = 0; i < 5; ++i) recentButtons[i].setBounds (x, 280 + i * 40, 520, 34);

        auto r = getLocalBounds();
        auto bar = r.removeFromTop (44).reduced (6);
        for (auto* b : { &home, &save, &saveAs, &add }) b->setBounds (bar.removeFromLeft (84).reduced (2));
        tone.setBounds (bar.removeFromRight (100).reduced (2));
        tempo.setBounds (bar.removeFromRight (160));
        title.setBounds (bar.reduced (10, 0));
        r.removeFromBottom (22);
        tabs.setBounds (r.removeFromBottom (juce::jlimit (140, juce::jmax (140, getHeight() / 2), tabs.getHeight())));
        browser.setBounds (r.removeFromLeft (juce::jlimit (120, 320, browser.getWidth())));
        browserEdge.setBounds (browser.getWidth() - 5, 0, 5, browser.getHeight());
        tabsEdge.setBounds (0, 0, tabs.getWidth(), 4);
        ruler.setBounds (r.removeFromTop (24));
        tracks.setBounds (r);
        layoutTracks();
    }

    void childBoundsChanged (juce::Component* c) override
    {
        if (! layingOut && (c == &browser || c == &tabs))
        {
            const juce::ScopedValueSetter<bool> guard (layingOut, true);
            resized();
        }
    }

private:
    std::vector<juce::Component*> homeItems()
    {
        std::vector<juce::Component*> v { &newName, &start, &open };
        for (auto& b : recentButtons) v.push_back (&b);
        return v;
    }
    std::vector<juce::Component*> studioItems() { return { &home, &save, &saveAs, &add, &title, &tempo, &tone, &browser, &ruler, &tracks, &tabs }; }

    void setScreen (bool studio)
    {
        inStudio = studio;
        for (auto* c : homeItems()) c->setVisible (! studio);
        for (auto* c : studioItems()) c->setVisible (studio);
        for (int i = 0; i < 5; ++i)
        {
            recentButtons[i].setVisible (! studio && i < recent.getNumFiles());
            recentButtons[i].setButtonText (recent.getFile (i).getFileNameWithoutExtension()
                                            + "   -   " + recent.getFile (i).getParentDirectory().getFullPathName());
        }
        resized();
        repaint();
    }

    void showHome() { source.on = false; tone.setToggleState (false, juce::dontSendNotification); setScreen (false); }

    void show (juce::ValueTree p, const juce::File& f)
    {
        data.removeListener (this);
        data = p;
        file = f;
        title.getTextValue().referTo (data.getPropertyAsValue ("name", nullptr));
        tempo.getValueObject().referTo (data.getPropertyAsValue ("tempo", nullptr));
        rebuild();
        data.addListener (this);
        dirty = f == juce::File();
        updateStatus();
        setScreen (true);
        grabKeyboardFocus();
    }

    void chooseOpen()
    {
        chooser = std::make_unique<juce::FileChooser> ("Open project", documents(), "*.trackloom");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [this] (const juce::FileChooser& c) { if (c.getResult() != juce::File()) openFile (c.getResult()); });
    }

    void saveProject (bool askWhere, std::function<void()> next)
    {
        if (! askWhere && file != juce::File()) { write (file, next); return; }
        chooser = std::make_unique<juce::FileChooser> ("Save project",
            documents().getChildFile (juce::File::createLegalFileName (data["name"].toString()) + ".trackloom"), "*.trackloom");
        chooser->launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles
                                  | juce::FileBrowserComponent::warnAboutOverwriting,
            [this, next] (const juce::FileChooser& c)
            {
                if (c.getResult() != juce::File()) write (c.getResult().withFileExtension ("trackloom"), next);
            });
    }

    void write (const juce::File& f, const std::function<void()>& next)
    {
        if (! project::save (data, f))
        {
            juce::NativeMessageBox::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, "Save failed", f.getFullPathName());
            return;
        }
        file = f;
        dirty = false;
        remember();
        updateStatus();
        if (next) next();
    }

    void remember()
    {
        recent.addFile (file);
        settings.getUserSettings()->setValue ("recent", recent.toString());
        settings.saveIfNeeded();
    }

    static juce::File documents() { return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory); }

    void rebuild()
    {
        rows.clear();
        mixer.strips.clear();
        for (auto t : data)
        {
            trackList.addAndMakeVisible (rows.add (new TrackControls (t, false)));
            mixer.addAndMakeVisible (mixer.strips.add (new TrackControls (t, true)));
        }
        layoutTracks();
        mixer.resized();
    }

    void layoutTracks()
    {
        trackList.setSize (juce::jmax (0, tracks.getMaximumVisibleWidth()), rows.size() * 58);
        for (int i = 0; i < rows.size(); ++i) rows[i]->setBounds (0, i * 58, trackList.getWidth(), 55);
    }

    void updateStatus()
    {
        auto* d = devices.getCurrentAudioDevice();
        status = juce::String (dirty ? "Unsaved changes" : "Saved") + (file == juce::File() ? "" : "  |  " + file.getFullPathName())
               + "  |  " + (d != nullptr && d->isPlaying() ? "Audio ready" : "No audio device " + audioError)
               + "  |  Mute, solo and volume are saved but not yet audible";
        repaint();
    }

    void markDirty() { dirty = true; updateStatus(); }
    void valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier&) override { markDirty(); }
    void valueTreeChildAdded (juce::ValueTree&, juce::ValueTree&) override { markDirty(); triggerAsyncUpdate(); }
    void valueTreeChildRemoved (juce::ValueTree&, juce::ValueTree&, int) override { markDirty(); triggerAsyncUpdate(); }
    void handleAsyncUpdate() override { rebuild(); }
    void timerCallback() override { if (inStudio) updateStatus(); }

    juce::ApplicationProperties settings;
    juce::RecentlyOpenedFilesList recent;
    juce::ValueTree data;
    juce::File file;
    bool dirty = false, inStudio = false, layingOut = false;
    juce::String status, audioError;
    juce::AudioDeviceManager devices;
    juce::AudioSourcePlayer player;
    Tone source;
    std::unique_ptr<juce::FileChooser> chooser;

    juce::TextEditor newName;
    juce::TextButton start { "Start New Project" }, open { "Open Project" }, recentButtons[5],
                     home { "Home" }, save { "Save" }, saveAs { "Save As" }, add { "+ Add Track" }, tone { "Test Tone" };
    juce::Label title;
    juce::Slider tempo;
    Browser browser;
    Ruler ruler;
    juce::Component trackList;
    juce::Viewport tracks;
    juce::OwnedArray<TrackControls> rows;
    Mixer mixer;
    PianoRoll roll;
    juce::TabbedComponent tabs { juce::TabbedButtonBar::TabsAtTop };
    juce::ResizableEdgeComponent browserEdge { &browser, nullptr, juce::ResizableEdgeComponent::rightEdge },
                                 tabsEdge { &tabs, nullptr, juce::ResizableEdgeComponent::topEdge };
};
}
