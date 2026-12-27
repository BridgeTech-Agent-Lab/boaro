# BoarO Foundation conformance

BoarO is an existing product retrofitted to the Foundation inheritance
contract. Its snapshot advances deliberately when BoarO adopts a Foundation
correction or capability.

## Foundation snapshot

- Source: `https://github.com/BridgeTech-Agent-Lab/foundation`
- Commit: `b40e11b90cb13dc600ab1cd3eeccecc869b52ea2`
- Adopted correction: the shared Foundation DEV contract now provides
  capability-aware identity/current-input pages and deterministic page and
  octave behavior.
- Copied framework files are listed in `foundation.snapshot`.

## Foundation Library

BoarO consumes the calibrated Foundation Library effects at:

- Revision: `342ae850190bd2b9b5136d72c00cdb54dce98eec`
- Baseline release: `foundation-library-v0.1.1`
- Effects: Discontinued OD and Baseket Balls

Neither BoarO effect exposes a player-facing MIX parameter. Both are full-wet
by default at their product boundary and now expose a volatile internal MIX
trimpot through the standard FX CAL page. Discontinued OD and Baseket Balls
therefore advertise SEL on their normal FX pages; the calibration value is
not part of the player-facing parameter list or MIDI map.

The FX CAL contract is deliberately product-local: SEL enters and cycles the
selected effect's calibration pages, FX returns to that effect's normal page,
and HOME exits the FX family from either view. Calibration values reset to
their compiled Library defaults on boot.

The product keeps its own page descriptors, parameter presentation, bypass
state, and internal-signal adapter. The Library owns the shared Q23 DSP.

BoarO now adapts Foundation Library calibration metadata into Foundation's
shared `FmCalibrationDescriptor`, `FmCalibrationState`, bounded adjustment
helpers, and standard `FX CAL` renderer. The two existing one-page MIX
calibration views retain their behavior while no longer owning a duplicate
calibration-page contract.

The GLO family’s `MAIN OUTPUT` page also uses Foundation’s standard main-output
renderer. Its existing `MAIN dB`, `DEFAULT`, `MASTER`, `RANGE`, `CONTROL`, and
`SAFE START` values and K1 behavior are unchanged.

## Adopted Foundation services

BoarO uses the shared ARP, CC, control, credits, DEV, display, encoder, FX,
gesture, instrument, LED, MIDI, note, page, and renderer services. The elapsed-time
ARP behavior and BoarO's product audio/interaction policy remain tested in the
BoarO workflow.

BoarO declares MIDI, keybed, and octave capabilities for the standard DEV
contract. DEV is modal: HOME exits to Product UI, SEL cycles the two shared
Foundation pages followed by BoarO's two diagnostic extension pages, and FX
does not leak into the normal FX router while DEV is active. The shared pages
show Foundation identity and current-input diagnostics; the extension pages
retain BoarO's mode, encoder, envelope, filter, and audio diagnostics.

## Intentionally omitted Foundation services

BoarO does not currently use the shared input pump, note-ownership, LFO,
persistence, or touch services. Its synth voice, envelope, filter, FX page
presentation, Library signal adapter, Pong mode, and product-specific gate
behavior remain local to BoarO.

## Product-owned extensions

The dual-oscillator voice, ladder filter, effect page UI and routing, Pong mode,
product UI, persistence schema, and release assets are BoarO-owned behavior.
