# BoarO

BoarO is a retro low-register bass synthesizer for the M-VAVE FM-1, created
by Haze Anderson under BridgeTech Dynamics. It is built on a pinned native
FM-1 Foundation snapshot and the open-source `fm1-base` packaging path.

![BoarO splash screen](boaro-splash-master.png)

## Current status

This repository is the BoarO release home. `v1.1.0` is the current published
release. The main branch also contains post-release development work, so an
untagged build should be treated as a test candidate rather than a release.

Recent development work has improved the elapsed-time arpeggiator behavior,
smoothed the live envelope marker, and rounded the VCF response display. The
next release will be planned after the remaining FX work is characterized.

## Instrument

- Variable, Toro, Tuba, and Bass presets;
- two oscillators, interval, mix, glide, envelopes, and a shared resonant
  low-pass filter;
- three raster-backed 240×240 Product UI screens with live waveform,
  envelope, and VCF displays;
- USB, TRS, and Bluetooth MIDI input with selectable receiving channel;
- a MIDI management page with tempo, clock, rate, pattern, and a four-mode
  arpeggiator;
- a post-filter FX page with Germanium Overdrive and Bass Balls-style twin
  dynamic filters, both bypassed by default;
- low-register external-MIDI protection, persistence, LED feedback, and a
  long-press PLAY/STOP panic function;
- long-press REC restoration of the Bouncy Bass-derived Variable state;
- the Foot of Geddy Lee easter egg and an on-device credits page.
- a playable Pong easter egg using mirrored Foot of Geddy Lee paddles.

## Foundation snapshot

The `foundation/` and `framework/` directories preserve the reusable native
services used while developing BoarO: encoder acceleration, gestures, MIDI
policy, display infrastructure, LED composition, panic handling, the
audio-neutral FX shell, the optional MIDI CC router, the full-canvas display
behavior, and elapsed-time ARP scheduling. This snapshot is synchronized to
Foundation commit `29c3edb`; BoarO's product layer is intentionally kept as a
snapshot so future Foundation changes cannot silently alter a released
instrument.

The native workflow pins `charlesvestal/fm1-base` at revision
`4860f8cd8ae671a8f69cccf279fbc1c2dc475680`. Foundation updates must be
deliberately reviewed and recorded before being incorporated here.

## FX development strategy

Germanium Overdrive and Bass Balls remain available on the BoarO FX page, but
their sound refinement is intentionally deferred until they have been tested
in the standalone Foundation Laboratory. The Laboratory and the separate
Foundation FX Library provide the repeatable signal paths, reference tests,
and parameter sweeps needed to establish behavior before changing BoarO's
production audio path.

## Build and release

The GitHub Actions workflow builds the native package, runs the host checks,
validates package identity, and publishes a three-file handoff candidate:

- `boaro-usb.fwsc`
- `SHA256SUMS`
- `README.md` with build provenance

Release tags use the form `boaro-v1.1.0`. Hardware flashing remains a
separate explicit operation. The release candidate must be tested on a real
FM-1 from stock V15 and from another firmware before Hub submission.

## Documentation

- [`docs/boaro-manual.html`](docs/boaro-manual.html) — player manual;
- [`docs/boaro-install-compatibility-matrix.md`](docs/boaro-install-compatibility-matrix.md)
  — installation and recovery notes;
- [`docs/boaro-hardware-flash-safety-gates.md`](docs/boaro-hardware-flash-safety-gates.md)
  — engineering safety record;
- [`fmhub.json`](fmhub.json) — The Firmware Hub card metadata.

## License and notices

Project-owned source is released under the Mozilla Public License 2.0. See
[`LICENSE`](LICENSE) and [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)
for the upstream and component licensing boundaries.
