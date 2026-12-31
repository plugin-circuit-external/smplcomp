// In place of the header that the Projucer writes.
#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

#if ! SMPLCOMP_HEADLESS
 #include <juce_audio_utils/juce_audio_utils.h>
 #include "BinaryData.h"
#endif

using namespace juce;
