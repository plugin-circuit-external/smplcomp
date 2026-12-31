# SMPLComp

A WCLAP port of [SMPLComp](https://github.com/p-hlp/SMPLComp) by Phillip Lamp (GPL-3.0-or-later, commit c228ec6; there are no releases, and the
project file names no version). It is not an official build.

Build: `scripts/build-port.sh ../smplcomp` in `circuit-forge`. The original has a Projucer file, `wclap/CMakeLists.txt` stands for it here.

It is the simplified version of the same author's [CTAGDRC](https://github.com/p-hlp/CTAGDRC).

## What was changed

- The settings are saved. The original forgets all of them when a project is closed.
- An infinite input sample silenced the original until it was loaded again. It recovers now, and so do the meters.
- Mono would have crashed the original, which reads a second channel. An empty block is left alone.
- A reset by the host clears the compressor's envelope.
- `SMPLCOMP_HEADLESS` leaves out the editor in the module. The levels for the meter come to the page from the module.
- JUCE 8.0.18 in place of 5.4.7.

## As in the original

- A new instance compresses from -20 dB with an attack of 10 ms, though it shows -10 dB and 2 ms, until these knobs are moved for the first
  time. Setting exactly the values that are shown changes nothing, but a host that rounds them when it sets them switches to the shown ones.
  A saved project keeps this.
- The parameter "Power" does nothing, and the editor has no button for it.
- The input gain also is on the dry signal of the mix.
- What the meter shows (input, output or gain reduction) isn't saved.
- With "Gain Reduction" selected the meter's menu opens scrolled to its end, because it has to fit into the window. Point at its arrow to get back.

## What works

Tested in Chromium, WebKit and Firefox: all knobs, a double click for the default, the meter with its three readings, sessions, and the page after
the audio was stopped.

The compressor gives the same samples as the original with JUCE 5.4.7.

## Not tested

The page in a native host, and touch.
