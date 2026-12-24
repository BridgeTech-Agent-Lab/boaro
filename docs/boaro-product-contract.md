# BoarO product contract

This document defines the product layer built on the frozen FM-1 Native
Instrument Foundation. It records the intended control contract and the
current implemented behavior; acoustic tuning remains an ongoing activity.

The native BoarO product layer now implements the controller-state portion of
this contract: Page 1/Page 2 labels, Variable-state retention, fixed preset
recall, preset-cycle state, Glide, Decay, and performance Octave state. Its
synthesis increment uses B frequency, A/B mix, mapped filter controls, and
mapped loudness attack, sustain, and decay in a dual-oscillator voice. Encoder
values are bounded to 128 positions, with bipolar controls using -64…63 and
ordinary parameter controls using 0…127 before DSP mapping. The fixed preset
states are deliberately provisional and still require final acoustic tuning.

BoarO now also uses the reusable Foundation arpeggiator. The short `ARP`
button press toggles it, while the MIDI page provides tempo, MIDI channel,
clock source, rate division, and up/down/ping-pong/random pattern controls.
GLO enters the global pages and remains lit; HOME exits them.

BoarO now exposes the shared Foundation `MAIN` output trim as the second GLO
page. GLO cycles between MIDI management and MAIN Output; HOME exits either
page. K1 adjusts MAIN from `-24 dB` through `0 dB`. This first validation build
uses a deliberate `0 dB` default so the hardware effect on BoarO's output can
be measured directly; MAIN remains attenuation, not a limiter or a separate
speaker/headphone router.

Preset persistence is deliberately tied to preset changes. When the PRESET
encoder selects a different mode, BoarO applies it immediately and schedules
one FM-1 persistent-storage write after the encoder settles. On the next
power-up the selected preset and current Variable working values are restored;
Big Filter starts fully open at `127`.
During normal operation, a long press of `REC` restores Variable to its
Bouncy Bass-derived starting state. This is separate from `SAVE`, which only
toggles the extended Decay behavior; the global Big Filter is preserved.
Ordinary encoder movement does not write flash; therefore edits made after the
last preset change are lost if the unit is powered off before another preset is
selected and the save-settle period completes. Big Filter, Glide, Decay, and
the performance octave remain transient performance state.

Tune and Beat now have their documented pitch roles: Tune applies a shared
±1.5-semitone offset to both oscillators, while Beat applies ±2% fine tuning to
Oscillator B. Host assertions cover both controls before hardware listening.

## Pong easter egg

Long-pressing `LFO` during normal Product UI operation enters a non-persistent
Pong game. The existing 34×48 Foot of Geddy Lee raster is reused for both
paddles: the right paddle uses the source orientation and the left paddle is
rendered as a horizontal mirror. `PRESET` controls the left paddle vertically;
the right paddle follows the ball with fixed, intentionally easy behavior. A
miss resets the ball to center without a score.

Paddle collisions trigger a short note selected uniformly from MIDI notes
`29..43` inclusive (F1 through G2) using the current patch. Pong consumes
physical and incoming MIDI notes while active, keeps `LFO` lit, sets PLAY/STOP's
dedicated red indicator, and exits on a short PLAY/STOP press. It does not
change or persist BoarO settings.

## Product identity

BoarO is a monophonic Taurus-inspired instrument. It has two intended styles:

- **Angry** — modeled toward the Taurus 205A behavior
- **Evil** — modeled toward the Behringer TORO behavior

Where the styles differ, Evil/TORO is the priority reference. No proprietary
code or confidential implementation details are to be copied; the work is a
clean-room behavioral and circuit-informed emulation.

## Modes and fixed presets

The product has four user-visible modes:

1. **Variable mode** — the live editable control state determines the sound;
   this is not one of the fixed presets.
2. **Toro** — fixed reference voicing.
3. **Tuba** — fixed reference voicing.
4. **Bass** — fixed reference voicing.

Toro, Tuba, and Bass are the fixed presets. Variable is the only mode whose
full parameter state is edited directly and retained as the player's working
sound. The fixed presets use the PRESET encoder cycle and the dedicated Big Filter
control; their filenames and reference recordings are not evidence that
unrelated controls were separately sampled.

The owner confirms that Toro's fixed voicing uses the settings recorded in
`toro_wavs/variable-settings.txt`. Toro and Variable now share the hardware-
tuned B FREQ startup position `-39`, adjusted from the earlier `-41` position
after the first R24 listening test. Variable allows edits. Tuba and Bass use
owner-provided initial settings; their final acoustic match remains provisional
and is guided by the reference WAVs and listening. See [BoarO preset evidence](boaro-preset-evidence.md).

Fixed recall opens Product Screen 2 so the global Big Filter is immediately
visible. Stored synthesis controls are locked in fixed modes, while Tune,
Beat, Big Filter, Glide, Decay, and Octave remain the approved live controls.
The current Product UI presents those states with the implemented Volume and
Filter screen layouts.

The BoarO keybed uses a fixed bass-pedal range of MIDI `17–43`, matching the
FM-1's 27 keys. `OCT-` selects the low performance range and `OCT+` selects
the high performance range, producing an effective range of MIDI `29–55` in
the high position. `ARP` toggles the arpeggiator. While active, held notes are
sequenced through the current patch and the ARP button remains illuminated.

External MIDI note-ons and note-offs are accepted only in the fixed range
`17–72`. This preserves BoarO's low boundary while extending the upper
boundary to C5, matching the Toro reference. It does not follow the current
OCTAVE selection; the touch keybed continues to follow the selected LOW/HIGH
range.

## Current FM-1 mapping

MASTER is always the volume control. The Big Filter control is also global and
affects every preset.

### Page 1 — pitch and loudness

| Source control | FM-1 control |
| --- | --- |
| Tune | Knob 1 |
| Beat | Knob 2 |
| Glide | Knob 3 |
| Big Filter | Knob 4 |

Oscillator B tracks oscillator A with a continuous, intentionally asymmetric
frequency interval. At the low, midpoint, and high physical positions of B
FREQ, the interval is respectively `A − 4`, `A + 6`, and `A + 26` semitones.
Fractional positions are retained so close settings can produce audible
beating; the control is not quantized to semitone steps.

### Page 2 — mixer and filter

| Source control | FM-1 control |
| --- | --- |
| B-Mix-A | SELECT |
| B Freq | Knob 1 |
| Sustain Volume | Knob 2 |
| Decay Volume | Knob 3 |
| Attack Volume | Knob 4 |

### Page 3 — filter contour

| Source control | FM-1 control |
| --- | --- |
| Cutoff | SELECT |
| Emphasis | Knob 1 |
| Contour Attack | Knob 2 |
| Contour Decay | Knob 3 |
| Contour Amount | Knob 4 |
| Big Filter / VCF macro | ALGORITHM |

On Product Screen 3, the bottom-right VCF response panel also shows the
shared Big Filter position. The `ALGORITHM` encoder adjusts that same Big
Filter value while Screen 3 is active; it does not create a second filter
parameter.

### Buttons

| FM-1 button | Action |
| --- | --- |
| SEL | Cycle Product UI screens; switch Developer UI diagnostic pages |
| OCT- | Select low performance range |
| OCT+ | Select high performance range |
| FX | Open the reusable FX shell; remains lit while active |
| ARP | Toggle the arpeggiator |
| PLAY/STOP | Panic/transport control; exits Credits and Pong pages |
| ENV | Reserved for future features |
| LFO | Enter Pong with a long press |
| HOME | Glide |
| SAVE | Decay |

The `PRESET` encoder cycles Variable, Toro, Tuba, and Bass and saves the
selected mode. It is not a Product UI parameter. Developer UI retains its
direct B-Mix-A diagnostic mapping so the filter and mix test fixtures remain
fully controllable.

## UI behavior

The Developer UI shows the active page, encoder labels, values, preset/style,
octave state, and diagnostics. In Variable mode it marks the page `EDIT`; in
fixed modes it marks the page `LOCK` and dims controls that do not affect the
selected sound.

Normal boot uses the three Product UI screens described below. `SEL` cycles
Performance → Volume → Filter → Performance. The global Big Filter remains
visually live on the Performance screen in fixed modes, while fixed-preset
controls on the Volume and Filter screens are visibly dimmed. Big Volume is a
static graphic because the FM-1's analog MASTER potentiometer is not a digital
encoder value.

While notes are held, the lower display area shows a compact twelve-note
keyboard resembling the Taurus pedal layout, with the active pitch class
highlighted. When no note is held, the lower area returns to the envelope
diagnostic readout.

R32 captures the boot choice by holding `EDIT`: a normal boot records Product
UI mode, while an `EDIT`-held boot records Developer UI mode. R32 displays a
visible `DEV` badge when Developer UI mode is selected. Normal boot now renders
Product Screen 1; the developer UI uses `SEL` for page navigation. In Variable
mode it toggles Page 1 and Page 2; fixed-preset recall still opens the
diagnostic filter page. The normal Product UI exposes the reusable FX shell;
Developer UI retains its diagnostic page policy.

R55 implemented the first three-screen Product UI pass. R56 replaced its text
glyphs with compact monochrome graphics: panel frames, graphical knobs,
positioned slider meters, and stateful button controls. The Product UI is a
visual control overview, not a second parameter store; all values remain the
same synthesis state exercised by the Developer UI.

R57 polishes the Volume and Filter layouts so the two primary controls occupy
the upper row and the three grouped controls occupy the lower row evenly.

R58 routes the physical controls to the visible Product UI screen. Performance
uses Knobs 1–4 for Tune, Beat, Glide, and Big Filter; Volume uses SELECT for
B-Mix-A and Knobs 1–4 for B FREQ, Sustain, Decay, and Attack; Filter uses
SELECT for Cutoff and Knobs 1–4 for Emphasis, Contour Attack, Contour Decay,
and Contour Amount.

R59 preserves Performance routing and refines the other two screens: Volume
uses K2/K3/K4 for Attack, Sustain, and Decay respectively; Filter uses
K2/K3/K4 for Contour Attack, Contour Decay, and Contour Amount respectively.

## Product UI wireframes

Conceptual placement references are stored in [`docs/ui/boaro/`](ui/boaro/),
and the approved raster masters and implementation decision are recorded with
the enhanced Product UI assets. These documents are design references rather
than pixel-perfect runtime specifications; the firmware adapts them to the
FM-1's display.

BoarO's product palette is white on matte black, with gray borders, secondary
labels, and disabled controls. The yellow/orange palette belongs to Killer
Bee, not BoarO.

The three product screens are:

1. **Performance** — the active preset name by itself (`VARIABLE`, `TORO`,
   `TUBA`, or `BASS`), knob-style Big Volume, Tune, Beat, and Big Filter,
   slider-style Glide amount, and Glide, Decay, and Octave buttons. There is no
   separate `PRESET` label.
2. **Volume** — slider-style B-Mix-A, B FREQ, Attack, Sustain, and Decay,
   grouped under `VOLUME`.
3. **Filter** — slider-style Cutoff, Emphasis, Contour Amount, Contour Attack,
   and Contour Decay, grouped under `FILTER`. The Contour labels may use two
   lines for legibility.

The product UI may show temporary values while a control is being moved, but
the resting presentation should emphasize visual positions and grouping over
numeric readouts. MASTER is represented as Big Volume because the platform
can read the physical MASTER potentiometer position; it is not an encoder.

Fixed recall currently opens on Page 2. The host fixture verifies fixed-state
locking, preservation of the global Big Filter, and restoration of Variable
edits when Variable is selected again. Hardware usability and control pickup
remain future validation work.

## Acceptance targets

Before calling BoarO product-ready, host and hardware tests should cover:

- Pitch, tuning, beat/detune, glide, and octave behavior
- Oscillator-B frequency and A/B mix
- Loudness attack, sustain, and decay
- Legato Glide with immediate first notes and held-note fallback
- Big Filter behavior on every preset
- Filter cutoff, emphasis, contour amount, attack, and decay
- Preset recall and Variable edit retention
- Encoder pickup or takeover behavior
- MASTER response and silent release
- TRS and USB MIDI behavior
- Power-cycle persistence where specified
- Audible comparison against the supplied reference recordings

The filter-release headphone anomaly investigation is closed: USB captures did
not clip, and the reported artifact was not reproducible with the known-good
studio headphones. The desktop headphones used in the first test are not
approved FM-1 validation equipment. Future evidence must record the exact
headphone model, cable, source path, and monitor level. When evidence and
circuit behavior disagree, use the documented circuit model and record the
decision.
