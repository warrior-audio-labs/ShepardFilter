# Shepard Filter — Acceptance Checklist (v1)

## Status
Designed 2026-12-20. NOT BUILT.

## Functional
- [ ] Mode switch: DJ Shepard / Normal Shepard.
- [ ] DJ Shepard: 0% center neutral, negative = LP Shepard feel, positive = HP Shepard feel.
- [ ] Normal Shepard: endless up/down sweep works.
- [ ] Direction Up/Down works.
- [ ] Rate changes motion speed (0.01–5.0 Hz).
- [ ] Frequency Bias shifts sweep center (20 Hz–10 kHz).
- [ ] Resonance works and is stable (no runaway/clipping).
- [ ] Mix dry/wet works.
- [ ] CV inputs/mode/amount work (Off/Attenuator/Attenuverter).
- [ ] Stereo in/out works; left input acts as mono when right unconnected.

## Accessibility / RackAccess
- [ ] All controls/ports have clear names.
- [ ] Standard VCV widgets only.
- [ ] No hidden-gesture-only essential action.
- [ ] Panel/tab order contiguous by functional group.
- [ ] No tab-order regressions.

## Stability / reliability
- [ ] No NaN/inf audio; outputs clamped/sane.
- [ ] No crashes on extreme settings/CV.
- [ ] Sample-rate safe.
- [ ] Existing patch/load defaults safe.

## Release/build
- [ ] Manifest major = 2.
- [ ] Clean build/dist.
- [ ] Hash-verified install.
- [ ] Test build copied to default test-build location.
- [ ] MemoryWrites updated.
- [ ] GitHub cross-platform publish + Battlestation refresh + live-machine copy only on explicit owner go-ahead.
