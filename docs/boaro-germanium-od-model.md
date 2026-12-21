# BoarO Germanium OD integration

BoarO uses the calibrated Germanium OD implementation from the Foundation
Library. It is a behavioral model of the Electro-Harmonix Germanium OD, not a
component-level recreation of the pedal.

The effect is always placed after BoarO's oscillator mix and shared filter:

`oscillators -> VCA -> shared VCF -> Germanium OD model -> master output`

The three controls are mapped as follows:

- **GAIN** increases the signal drive into an asymmetric soft-clipping stage.
- **BIAS** shifts the positive and negative operating limits in opposite
  directions, producing asymmetric germanium-like response.
- **VOLTS** changes the available headroom from a nominal full-supply setting
  toward a lower, starved-voltage setting.

The current calibrated defaults are Gain 110, Bias 24, and Volts 8. The FX
page exposes the controls on K1, K2, and K3; K4 is intentionally unused because
the reference pedal has three controls. The canonical effect behavior and
parameter definitions live in the pinned Foundation Library revision.

BoarO owns the page, bypass, routing, and control presentation; the Library
owns the DSP implementation.
