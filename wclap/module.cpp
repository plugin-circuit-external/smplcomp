/*
    SMPLComp as module.wasm: the original's processor, wrapped by the kit's plugin.cpp. SMPLCOMP_HEADLESS leaves out the editor,
    which is ui.wasm (editor.cpp). sync.h lists what the module sends it.
*/

#include "sync.h"

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

namespace
{
using namespace smplcomp_sync;

struct Page final : wclap_juce::PageExtension
{
    void opened() override { sent.reset(); }

    void update (juce::AudioProcessor& processor, const Sender& send) override
    {
        auto& p = static_cast<SmplcompAudioProcessor&> (processor);
        const Levels levels { p.gainReduction.get(), p.currentInput.get(), p.currentOutput.get() };
        if (sent == levels)
            return;

        sent = levels;
        send (kLevels, &levels, sizeof (levels));
    }

private:
    std::optional<Levels> sent;
};
} // namespace

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<Page>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_AUDIO_EFFECT, CLAP_PLUGIN_FEATURE_COMPRESSOR, CLAP_PLUGIN_FEATURE_STEREO, nullptr };

    static const PluginInfo info {
        "com.github.p-hlp.smplcomp", // the original has no CLAP and only the Projucer's "yourcompany"
        JucePlugin_Name,
        JucePlugin_Manufacturer,
        "https://github.com/p-hlp/SMPLComp",
        JucePlugin_VersionString,
        "Simple compressor with a soft knee, parallel mix and level metering",
        features,
        "/ui/index.html",
        400,
        260
    };

    return info;
}
