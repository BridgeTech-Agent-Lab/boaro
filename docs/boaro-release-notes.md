# BoarO release notes

## Current development status after v1.1.5

The latest published BoarO release is `v1.1.5`. The current `main` branch is
the next development line and has not been assigned a release tag.

Since v1.1.5, the development line has:

- adopted the Foundation random-ARP correction for short four- and eight-note
  patterns;
- added the global MAIN output trim, currently starting at `0 dB` for
  validation and adjustable down to `-24 dB`;
- stabilized GLO navigation across MIDI Management and MAIN Output;
- renamed the two product-visible effects to Discontinued OD and Baseket
  Balls, while retaining their canonical Foundation Library implementations;
- updated the BoarO page expectations and current documentation.

These changes remain unreleased until a new release is deliberately created.

## Closed headphone-output anomaly investigation

An audible clipping-like transient was reported during headphone monitoring
with MAIN at `0 dB` and MASTER fully open. USB captures did not show digital
clipping, and the artifact could not be reproduced with the known-good studio
headphones.

The artifact was isolated to the desktop headphones used for the first test,
which are now unsuitable for FM-1 validation. No BoarO DSP change was made.
Future headphone tests must record the exact headphone model, cable, source
path, and monitor level, using the known-good studio headphones as reference
equipment.


## Next release candidate

This candidate keeps BoarO's player-facing behavior and control layout stable
while bringing its two effects onto the canonical Foundation Library models.

- Discontinued OD now uses the pinned Foundation Library implementation.
- Baseket Balls now uses the pinned Foundation Library implementation.
- BoarO retains its product-owned effect pages, bypass state, parameter
  presentation, and post-filter routing.
- The native workflow now pins the Foundation Library dual-lane contract and
  shared effect-fixture revision
  `342ae850190bd2b9b5136d72c00cdb54dce98eec`.
- The current Library revision adds internal MIX calibration metadata for
  Discontinued OD and Baseket Balls. BoarO exposes those values only through
  the volatile FX CAL page, while keeping the player-facing FX controls
  unchanged;
  BoarO's Discontinued OD and Baseket Balls remain full-wet and retain their
  existing three-control and two-control layouts.
- Both effects remain bypassed by default.
- The Foundation page contract remains in force: FX pages cycle with `FX`,
  `HOME` exits MIDI and FX pages, and `PLAY/STOP` remains transport/panic
  rather than a page-exit control.
- The BoarO manual tracks the current development line and identifies v1.1.5
  as the latest published release.

The Foundation Library revision is pinned by the BoarO native workflow. The
Library is the source of truth for shared effect DSP; BoarO-specific UI,
routing, bypass behavior, and product presentation remain in this repository.

## v1.1.5

- Moved BoarO into the current Firmware Hub identity namespace.
- Published the compact release identity and updated web installer assets.

## v1.1.2–v1.1.4

- Published the styled manual and release-aware web installer.
- Migrated release identities to the compact Firmware Hub encoding.
- Hardened the pinned native build and release package validation.

## v1.1.1

- Updated the three product screens and live visual overlays.
- Aligned MIDI and FX page behavior with the Foundation page contract.
- Updated the user manual and release documentation.
