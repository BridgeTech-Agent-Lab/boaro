# BoarO release notes

## Next release candidate

This candidate keeps BoarO's player-facing behavior and control layout stable
while bringing its two effects onto the canonical Foundation Library models.

- Germanium Overdrive now uses the pinned Foundation Library implementation.
- Bass Balls now uses the pinned Foundation Library implementation.
- BoarO retains its product-owned effect pages, bypass state, parameter
  presentation, and post-filter routing.
- The native workflow now pins the Foundation Library dual-lane contract and
  shared effect-fixture revision
  `6406621c7b11a77baeb28bceececcbe3f3942a43`.
- Both effects remain bypassed by default.
- The Foundation page contract remains in force: FX pages cycle with `FX`,
  `HOME` exits MIDI and FX pages, and `PLAY/STOP` remains transport/panic
  rather than a page-exit control.
- The BoarO manual is current through the v1.1.1 public release and documents
  the current effect and page behavior.

The Foundation Library revision is pinned by the BoarO native workflow. The
Library is the source of truth for shared effect DSP; BoarO-specific UI,
routing, bypass behavior, and product presentation remain in this repository.

## v1.1.1

- Updated the three product screens and live visual overlays.
- Aligned MIDI and FX page behavior with the Foundation page contract.
- Updated the user manual and release documentation.
