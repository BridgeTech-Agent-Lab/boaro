# BoarO Foundation conformance

BoarO is an existing product retrofitted to the Foundation inheritance
contract. Its snapshot remains deliberately pinned until BoarO needs another
Foundation correction or capability.

## Foundation snapshot

- Source: `https://github.com/BridgeTech-Agent-Lab/foundation`
- Commit: `29c3edb415be40c3c9dcabfcea2a5ca187130732`
- Copied framework files are listed in `foundation.snapshot`.

## Adopted Foundation services

BoarO uses the shared ARP, CC, control, credits, display, encoder, FX,
gesture, instrument, LED, MIDI, page, and renderer services. The elapsed-time
ARP behavior and BoarO's product audio/interaction policy remain tested in the
BoarO workflow.

## Intentionally omitted Foundation services

BoarO does not currently use the shared input pump, note-ownership, LFO,
persistence, or touch services. Its synth voice, envelope, filter, FX models,
Pong mode, and product-specific gate behavior remain local to BoarO.

## Product-owned extensions

The dual-oscillator voice, ladder filter, Germanium OD, Bass Balls-style FX,
Pong mode, product UI, persistence schema, and release assets are BoarO-owned
behavior.
