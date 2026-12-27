# BoarO native product layer

This directory is the native BoarO product layer built from the frozen FM-1
Native Instrument Foundation. It establishes BoarO-specific identity,
metadata, workflow, host-test boundaries, synthesis, controls, and Product UI.

The product provides two band-limited oscillators, a B interval, A/B mix, a
shared low-pass filter, mapped loudness and filter contours, and the Toro,
Tuba, Bass, and Variable states. Variable edits are retained during the
session. The Product UI provides three raster-backed screens, live controls,
waveform and envelope displays, the VCF response display, and a developer
inspection mode.
Page encoder values are currently bounded to 128
positions: bipolar controls use -64…63, while ordinary parameter controls use
0…127 before they are mapped into DSP ranges. The low-pass cutoff starts at
127 (fully open), the amplitude sustain target follows held notes, and new
gates restart the attack with an extended Decay release range. The UI shows
live Gate state separately from the Glide and Decay flags.

Preset persistence is committed shortly after you change presets with the
`PRESET` encoder, once the encoder has settled. BoarO restores the selected
preset and the Variable working controls after power-up. Big Filter starts
fully open at `127` on power-up. Turning the unit off immediately after an
encoder change, before the brief save-settle period completes, discards that
unsaved change. Big Filter, Glide, Decay, and the performance octave are not
persisted. During normal operation, a long press of `REC` restores Variable to
its Bouncy Bass-derived starting state without changing the global Big Filter;
`SAVE` remains the independent Decay toggle.

The source default version is defined in `version.h` as `1.1.0`; tagged CI
builds replace it with the release version. The latest published release is
`v1.1.5`. The splash renders the tagged release version in the lower-right
position shown by `docs/ui/boaro/boaro-splash-version-position.png`; the
current `main` branch contains post-v1.1.5 validation work and is not itself a
published release.
BoarO's community identity namespace is `FM-1_8311`: development packages
report `FM-1_831100`, and release packages use the compact `major`, `minor`,
and two-digit patch form. For example, v1.1.4 reports `FM-1_83111104`.
The Developer UI identifies a development build as `BOARO 1.1.0
g<short-commit>`; tagged CI builds use the tagged release version. CI
generates the commit identity; standalone local builds use `local`.
During normal operation, holding `EDIT` for approximately 1.5 seconds opens
the Credits and notices page. `OCT-` or `OCT+` returns to Product Screen 1.
Holding `EDIT` during power-on selects Developer UI mode. The Credits page
also displays the package's generated `FM-1_` identity in its lower-right
corner.
Normal boot renders the Product UI, while holding `EDIT` during boot selects
the Developer UI. Product Screens 1–3 now use the approved 240×240 raster
mockups as their visual base. The firmware overlays live preset names, knob
and slider positions, button state, range state, active-note information, and
a low-rate filtered-output waveform trace on Screen 1, a live volume-envelope
curve on Screen 2, and a live estimated VCF response curve on Screen 3.
The full-color BoarO splash is also a 240×240 packed raster generated from
`docs/ui/boaro/boaro-splash-master.png`. The raster source PNGs and
deterministic C-header generators live in `ui/` and
`tools/generate_boaro_ui_assets.py` / `tools/generate_boaro_splash_assets.py`.
It is displayed once through fm1-base's `APP_SPLASH` hook for approximately
three seconds before the Product or Developer UI starts. The published
`boaro-v1.1.5` package preserves that behavior while using the current
repository identity.

The physical control LEDs use fm1-base's multiplexed light layers. BoarO gives
the panel and keybed a low glow, promotes active Glide, Decay, Octave, page,
Developer UI, and PLAY states to the bright layer, and lights the currently
held or in-range MIDI-selected key brightly. The LED brightness behavior is
independent of the on-screen octave shading.

The `PRESET` encoder cycles Variable, Toro, Tuba, and Bass and saves the
selected patch. `SEL` cycles the three Product UI screens. `OCT-` selects the
low performance range and `OCT+` selects the high performance range; they are
an always-on pair rather than an on/off toggle. `ARP` toggles the four-pattern
arpeggiator. `FX` opens the post-filter effects page: `FX` cycles
Discontinued OD and Baseket Balls, `SELECT` bypasses or enables the selected effect, and
`HOME` exits. Press `SEL` on either effect to open its `FX CAL` page, where K1
adjusts the internal `MIX TRIMPOT`; `SEL` advances calibration pages, `FX`
returns to the normal effect page, and `HOME` exits. Both effects default to
bypassed and use the pinned Foundation Library DSP models. Holding `EDIT` during
boot selects the Foundation DEV contract: the first two pages show identity and
current input, `SEL` then opens BoarO's two diagnostic pages, and a short `HOME`
press returns to Product UI. `FX` is isolated while DEV is active. `OCT-` and
`OCT+` report the standard diagnostic octave on every DEV page; on BoarO's two
product diagnostic pages they also retain the mode-cycle extension.

Short-press `GLO` to open the global pages. BoarO starts on receiving channel
1; turn `K1` to select any channel from 1 through 16. The selected channel
applies to USB, TRS, and Bluetooth MIDI input. Press `GLO` again to cycle to
MAIN Output; `K1` adjusts its trim from -24 dB to 0 dB, and `HOME` exits.
The current validation build starts MAIN at 0 dB, so start with MASTER low.
The selected channel is stored with BoarO settings.

Long-press `LFO` during normal Product UI operation to enter the Pong easter
egg. The game uses mirrored Foot of Geddy Lee rasters as the left and right
paddles, `PRESET` moves the left paddle, and a deliberately easy fixed-motion
opponent controls the right paddle. Paddle hits play a random MIDI note from
29 through 43 (F1 through G2) through the current patch. The LFO button stays
lit while Pong is active and PLAY/STOP glows red as the exit indicator; short-
press PLAY/STOP to return to Product Screen 1. Pong does not alter or persist
synth settings.

External MIDI note-ons and note-offs are accepted only in MIDI range `17..72`.
This retains BoarO's existing low boundary while extending the upper boundary
to C5, matching the Toro reference. The range is independent of the selected
performance octave; the FM-1 touch keybed retains its normal LOW/HIGH behavior.

BoarO recognizes MIDI CC 123 (All Notes Off) and CC 120 (All Sound Off) on
the selected channel. A long press of `PLAY/STOP` performs a local hard panic:
it clears MIDI and physical note ownership, stops the gate and envelopes, and
preserves all patch, range, and MIDI-channel settings.

The approved enhanced Product UI masters are in
[`docs/ui/boaro/enhanced-screens/`](../../docs/ui/boaro/enhanced-screens/),
with the 240×240 integration and palette-reduction decision recorded in
[`docs/decisions/boaro-enhanced-product-ui.md`](../../docs/decisions/boaro-enhanced-product-ui.md).
The conceptual Product UI wireframes are in
[`docs/ui/boaro/`](../../docs/ui/boaro/). They define the three implemented
screen families: Performance, Volume, and Filter. They remain placement
references rather than final pixel dimensions.

The application source begins as a product snapshot of `foundation/`. Future
changes must keep Foundation regression coverage and should be deliberate
about whether behavior belongs in the reusable foundation or in BoarO.
