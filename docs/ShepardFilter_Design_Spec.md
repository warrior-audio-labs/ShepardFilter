# Shepard Filter — Design Spec (v1)

## Status
Designed 2026-12-20. **NOT BUILT**. Do not build until the owner gives explicit go-ahead. When built, follow the full mandatory completion cycle (bug/accessibility/stability/reliability sweeps, behaviour-preserving cleanup, safe refinements, manifest major = 2 check, clean hash-verified install, test-build copy to default test-build location, memory update). Publish to GitHub / refresh Battlestation / copy to live-machine location only on explicit owner go-ahead.

## Locked description (owner-provided, reviewed)
This is **Shepard Filter**, a plugin module for VCV Rack. It is a Shepard-tone-style filter, which applies the Shepard-tone effect to filtering rather than sound generation.

It has a very special mode called **DJ mode**. This gives you a DJ-style Shepard filter, allowing you to make DJ-style filter effects with a Shepard character.

I made this because VCV Rack was lacking this effect in a dedicated module. Stereo in/out (left input acts as mono when the right input is not connected). It is 100% compatible with RackAccess and should be 100% usable by blind users using screen readers.

It was vibe-coded with AI (OpenCode specifically). I am not a software developer and I do not claim to be one. If you are a user, feel free to enjoy the plugin and submit any bugs or errors you encounter. If you are a developer and feel that you can make a meaningful contribution to the project, then please feel free to submit your contributions for review.

## Purpose
Shepard Filter is an accessible RackAccess-first VCV Rack audio effect module that creates a **Shepard-tone/barberpole filter illusion**: filter movement that seems to rise or fall endlessly.

It includes a special **DJ Shepard** mode that behaves like a DJ filter but with Shepard-style motion.

## Scope (v1)
- One module/plugin package: `ShepardFilter` (separate plugin, not combined with Phaser/Flanger). Plugin slug/model: `ShepardFilter` (manifest major must be 2).
- Stereo audio in/out. Left input acts as mono when right input is unconnected. Mono/stereo handling must be clear and stable.
- Two modes:
  - **DJ Shepard**: one main DJ Filter macro. Center (0%) = neutral. Left = Shepard-style low-pass/downward feel. Right = Shepard-style high-pass/upward feel.
  - **Normal Shepard**: normal endless rising/falling Shepard filter sweep with Frequency Bias.
- Direction Up/Down.
- Rate (0.01–5.0 Hz), Resonance (0–100%), Frequency Bias (20 Hz–10 kHz), Mix (0–100%).
- CV control for key parameters with clear CV mode/amount semantics (`Off/Attenuator/Attenuverter`).
- Standard VCV controls/ports only. No hidden gestures.

## Non-goals (v1)
- No menu-only essential controls.
- No visual-only feedback.
- No polyphonic internal voice management beyond normal audio/CV handling (v1 audio path is stereo/mono as defined).
- No built-in presets beyond normal Rack patch/preset behaviour.

## Accessibility / RackAccess (non-negotiable)
- Full RackAccess compatibility.
- All important controls exposed as standard Rack params/inputs/outputs with clear spoken names.
- Contiguous functional groups in panel layout and tab order.
- No hidden-gesture-only actions.
- Real units/clear value labels where possible.
- No tab-order explosion.
- Accessibility, stability, reliability, and cross-machine compatibility must not regress.

## Audio behaviour (design intent)
- Shepard/barberpole illusion: layered/crossfaded filter movement creates the impression of endlessly rising or falling filtering.
- DJ Shepard mode:
  - Center: neutral (no strong LP/HP bias; dry/neutral as appropriate).
  - Left of center: low-pass character with Shepard-style downward motion feel.
  - Right of center: high-pass character with Shepard-style upward motion feel.
  - The macro should feel musical and predictable, not jumpy.
- Normal Shepard mode:
  - Continuous Shepard sweep up or down based on Direction and Rate.
  - Frequency Bias sets the center area of the sweep.
- Resonance controls emphasis at moving filter bands/edges (clamped for stability).
- Mix blends dry/wet.

## Signal path
1. Input (stereo; left normalled to right/mono as defined).
2. Shepard filter engine (DJ or Normal mode).
3. Dry/wet mix.
4. Stereo output.

## Risks / watch items
- Tab-order regressions (known prior issue in other modules) — must verify contiguous grouping.
- CPU spikes from too many filter stages — keep stage count fixed/reasonable for v1.
- Resonance instability/clipping — clamp and protect.
- DJ mode center detent/neutral behaviour must be obvious and stable.
- CV semantics must match labels (Off/Attenuator/Attenuverter convention used in project modules).

## Build-readiness notes
- Manifest `version` must start with `2.` (Rack 2 ABI major). Check before packaging.
- IDs/params/ports append-only once built.
- Use standard VCV widgets/components only.
- Keep panel/tab order contiguous by group: Main/Mode, Motion, Tone/Output, CV, Audio I/O.
- Feedback/resonance and output paths must be clamped/safe (no NaN/inf, no runaway).
- CPU must remain bounded (fixed/reasonable filter stage count).

## Acceptance (high level)
- Mode switch changes DJ/Normal behaviour.
- DJ control gives neutral center (0%), LP-left, HP-right Shepard-style behaviour.
- Direction/Rate/Resonance/Frequency Bias/Mix work and are clearly named.
- Stereo/mono input rule works.
- No crashes, no unstable audio, no accessibility regressions.
