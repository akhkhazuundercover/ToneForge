
#include <juce_audio_utils/juce_audio_utils.h>
#include <atomic>

class MainComponent final : public juce::AudioAppComponent
{
public:
    MainComponent()
    {
        setAudioChannels(1, 2);

        title.setText("ToneForge", juce::dontSendNotification);
        title.setFont(juce::FontOptions(28.0f));
        title.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(title);

        status.setText(
            "Audio passthrough prototype",
            juce::dontSendNotification
        );
        status.setJustificationType(juce::Justification::centred);
        addAndMakeVisible(status);

        gainSlider.setRange(0.0, 2.0, 0.01);
        gainSlider.setValue(1.0);
        gainSlider.setTextValueSuffix("x gain");
        gainSlider.setTextBoxStyle(
            juce::Slider::TextBoxBelow, false, 100, 25
        );
        gainSlider.onValueChange = [this]
        {
            gain.store(
                static_cast<float>(gainSlider.getValue())
            );
        };
        addAndMakeVisible(gainSlider);

        setSize(500, 260);
    }

    ~MainComponent() override
    {
        shutdownAudio();
    }

    void prepareToPlay(int, double) override {}

    void getNextAudioBlock(
        const juce::AudioSourceChannelInfo& info
    ) override
    {
        auto* device = deviceManager.getCurrentAudioDevice();

        if (device == nullptr ||
            device->getActiveInputChannels().countNumberOfSetBits() == 0)
        {
            info.clearActiveBufferRegion();
            return;
        }

        auto* buffer = info.buffer;
        const int start = info.startSample;
        const int samples = info.numSamples;
        const float level = gain.load();

        // Copy the mono guitar input to the second output channel.
        if (buffer->getNumChannels() >= 2)
        {
            buffer->copyFrom(
                1, start, *buffer, 0, start, samples
            );
        }

        // Apply the same gain to the output channels.
        for (int channel = 0;
             channel < juce::jmin(2, buffer->getNumChannels());
             ++channel)
        {
            buffer->applyGain(
                channel, start, samples, level
            );
        }

        // Clear any extra channels we are not using.
        for (int channel = 2;
             channel < buffer->getNumChannels();
             ++channel)
        {
            buffer->clear(channel, start, samples);
        }
    }

    void releaseResources() override {}

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xff17191e));
        g.setColour(juce::Colour(0xffb9c5d6));
        g.drawRoundedRectangle(
            getLocalBounds().toFloat().reduced(12.0f),
            12.0f, 1.0f
        );
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced(24);

        title.setBounds(area.removeFromTop(48));
        area.removeFromTop(8);
        status.setBounds(area.removeFromTop(30));
        area.removeFromTop(12);
        gainSlider.setBounds(area.removeFromTop(90));
    }

private:
    juce::Label title;
    juce::Label status;
    juce::Slider gainSlider;
    std::atomic<float> gain { 1.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};

class ToneForgeApplication final : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override
    {
        return "ToneForge";
    }

    const juce::String getApplicationVersion() override
    {
        return "0.1.0";
    }

    void initialise(const juce::String&) override
    {
        window = std::make_unique<MainWindow>(getApplicationName());
    }

    void shutdown() override
    {
        window.reset();
    }

private:
    class MainWindow final : public juce::DocumentWindow
    {
    public:
        explicit MainWindow(const juce::String& name)
            : DocumentWindow(
                name,
                juce::Colour(0xff17191e),
                juce::DocumentWindow::allButtons
            )
        {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);
            centreWithSize(getWidth(), getHeight());
            setVisible(true);
        }

        void closeButtonPressed() override
        {
            juce::JUCEApplication::getInstance()->systemRequestedQuit();
        }
    };

    std::unique_ptr<MainWindow> window;
};

START_JUCE_APPLICATION(ToneForgeApplication)
