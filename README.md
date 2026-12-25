# BoarO

![BoarO splash screen](boaro-splash-master.png)

BoarO is a focused low-register bass synthesizer for the M-VAVE FM-1. It is
designed around one idea: make deep, immediate, playable bass without asking
the player to navigate a complicated instrument.

Choose a sound, play the keybed, and shape the result with the controls in
front of you. BoarO keeps its attention on bass—its range, its weight, its
movement, and the character of a resonant filter—so the instrument feels quick
to understand and rewarding to keep playing.

## Required Foundation inheritance

BoarO is built from the pinned FM-1 Foundation snapshot recorded in
[`foundation.snapshot`](foundation.snapshot). The native workflow verifies
that inheritance contract before building the product. BoarO keeps its voice,
interface, and product behavior here while reusing the shared Foundation
services and the pinned Foundation Library effects.

## What BoarO does well

- Four bass voices: Variable, Toro, Tuba, and Bass;
- Two oscillators with interval, mix, glide, and envelope controls;
- A shared resonant low-pass filter with a live VCF display;
- Live waveform and envelope displays across three performance screens;
- Foundation Library Discontinued OD and Baseket Balls effects,
  bypassed by default;
- Internal MIX calibration trimpots for both effects, available through the
  FX CAL page without adding player-facing controls;
- A built-in arpeggiator with selectable tempo, clock, rate, and pattern;
- USB, TRS, and Bluetooth MIDI with selectable receiving channel;
- a global MAIN output trim for testing the complete product signal level;
- A low-register performance range that keeps external MIDI focused on bass.

## Start playing

1. Turn the PRESET encoder to choose a bass voice.
2. Play the FM-1 keybed.
3. Use the three performance screens to shape the sound:
   - Performance: tune, beat, glide, and the Big Filter macro;
   - Volume: oscillator mix, bass frequency, attack, sustain, and decay;
   - VCF: cutoff, emphasis, contour attack, contour decay, and contour amount.
4. Press FX to explore the effects. Press FX again to move between effects;
   turn SELECT to bypass or enable the current effect. Press SEL to enter the
   selected effect's FX CAL page; HOME exits either FX view and FX returns
   from calibration to the normal effect page.

HOME exits the MIDI and FX pages. PLAY/STOP is reserved for transport and
panic. OCT− and OCT+ select the lower and higher bass ranges.

## MIDI and arpeggiation

Press GLO to open the global pages. The first page provides receiving-channel,
tempo, clock, rate, and pattern controls. Press GLO again for MAIN output
trim; K1 adjusts it from -24 dB to 0 dB and HOME exits. The current validation
build starts MAIN at 0 dB so its effect can be measured directly. Start with
the MASTER control low, especially with headphones, pedals, mixers, or the
built-in speaker. USB and TRS MIDI are supported, and incoming MIDI Start,
Continue, and Stop messages can control the arpeggiator.

Press ARP to toggle the arpeggiator. It sequences the currently held keybed or
MIDI notes using the selected pattern and timing.

## Installation

Use the [BoarO web installer](https://www.hazeanderson.com/boaro/install.html)
or download a tagged package from the
[GitHub releases page](https://github.com/BridgeTech-Agent-Lab/boaro/releases).
Development builds are for testing; use a published release for normal
installation.

The complete [BoarO user manual](docs/boaro-manual.html) covers every control,
page, MIDI behavior, effect parameter, and installation detail.
The [release notes](docs/boaro-release-notes.md) summarize public and current
development changes. The latest published release is `v1.1.5`; the current
`main` branch may contain unreleased validation work.

## Project and licensing

BoarO was created by Haze Anderson with OpenAI Codex assistance and is built on
the open-source [fm1-base project](https://github.com/charlesvestal/fm1-base),
created and maintained by Charles Vestal, the reusable FM-1 Foundation
services, and the calibrated [Foundation Library](https://github.com/BridgeTech-Agent-Lab/foundation-library)
effects.

Project-owned source is released under the Mozilla Public License 2.0. See
[`LICENSE`](LICENSE) and [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md) for
the complete licensing boundaries.
