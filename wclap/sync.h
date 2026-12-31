/*
    What the engine (module.wasm) sends to the editor (ui.wasm) beside parameters and states. Both hold a complete
    SmplcompAudioProcessor, but the editor's never plays.

        levels  module -> UI   Levels for the meter in dB, when they have changed
*/

#pragma once

#include "PluginProcessor.h"

#include <wclap_juce/protocol.h>

namespace smplcomp_sync
{
constexpr uint8_t kLevels = juce::webclap::protocol::firstPluginType;

struct Levels
{
    float gainReduction, input, output;
    bool operator== (const Levels&) const = default;
};
} // namespace smplcomp_sync
