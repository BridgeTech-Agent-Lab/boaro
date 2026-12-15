# BoarO Germanium OD model

This is the first behavioral model of the Electro-Harmonix Germanium OD. It
is not presented as a component-level recreation of the pedal. The model is
intended to reproduce the useful control relationships while leaving room for
comparison against the physical reference pedal.

The effect is always placed after BoarO's oscillator mix and shared filter:

`oscillators -> VCA -> shared VCF -> Germanium OD model -> master output`

The three controls are mapped as follows:

- **GAIN** increases the signal drive into an asymmetric soft-clipping stage.
- **BIAS** shifts the positive and negative operating limits in opposite
  directions, producing asymmetric germanium-like response.
- **VOLTS** changes the available headroom from a nominal full-supply setting
  toward a lower, starved-voltage setting.

The initial neutral state is Gain 0, Bias 64, and Volts 127. At that setting
the model is intended to remain close to transparent for normal BoarO levels.
The FX page exposes the controls on K1, K2, and K3; K4 is intentionally unused
because the reference pedal has three controls.

This first pass should be treated as a listening prototype. The next tuning
round should compare controlled settings on the physical pedal, especially
Bias and low-Volts behavior, before we describe the model as faithful.
