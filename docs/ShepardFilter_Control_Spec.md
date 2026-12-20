# Shepard Filter — Control Spec (v1)

## Status
Designed 2026-12-20. NOT BUILT. Append-only IDs when built; manifest major = 2.

## Panel / control groups (contiguous tab order)

### 1) Main / Mode
- **Mode** (switch): `DJ Shepard` / `Normal Shepard` (default `DJ Shepard`)
- **DJ/Filter** (knob): main macro control, -100% to +100% (default 0%, center).
  - DJ Shepard mode: 0% = neutral, negative = LP/downward Shepard feel, positive = HP/upward Shepard feel.
  - Normal Shepard mode: filter position/bias amount around center.

### 2) Motion
- **Direction** (switch): `Up` / `Down` (default `Up`).
- **Rate** (knob): Shepard motion speed, 0.01 Hz to 5.0 Hz (default 0.20 Hz).
- **Frequency Bias** (knob): center frequency/bias area for sweep, 20 Hz to 10 kHz (default 1 kHz).

### 3) Tone / Output
- **Resonance** (knob): resonance/emphasis, 0% to 100% (default 20%, clamped safe range).
- **Mix** (knob): dry/wet mix, 0% to 100% (default 100%).

### 4) CV
All CV inputs are standard VCV inputs. CV is safely scaled/clamped to parameter ranges.
- **DJ/Filter CV Input** + **DJ/Filter CV Mode** (`Off/Attenuator/Attenuverter`) + **DJ/Filter CV Amount** (0% to 100%, default 100%)
- **Rate CV Input** + **Rate CV Mode** + **Rate CV Amount** (0% to 100%, default 100%)
- **Mix CV Input** + **Mix CV Mode** + **Mix CV Amount** (0% to 100%, default 100%)
- (Optional at build only if stable/simple: Resonance CV / Frequency Bias CV with same Mode/Amount pattern; not required for v1.)

### 5) Audio I/O
- **Audio In L (Mono)** (input)
- **Audio In R** (input, normalled to L when unconnected)
- **Audio Out L (Mono)** (output)
- **Audio Out R** (output)

Output behaviour: stereo processing when both channels are active. If right input is unconnected, left input is processed as mono source; outputs provide a stable mono-compatible signal.

## Defaults (proposed)
- Mode: DJ Shepard
- DJ/Filter: 0% (center/neutral)
- Direction: Up
- Rate: 0.20 Hz
- Frequency Bias: 1 kHz
- Resonance: 20%
- Mix: 100%
- CV modes: Off
- CV amounts: 100%

## Accessibility notes
- Clear names include “Shepard” and function (DJ/Filter, Direction, Rate, Frequency Bias, Resonance, Mix).
- No hidden gestures.
- CV mode order must match existing project convention: `Off, Attenuator, Attenuverter`.
- Tab order follows group order above.
- All controls use standard VCV widgets and real units/labels where possible.
