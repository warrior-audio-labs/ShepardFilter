# Shepard Filter — Implementation Plan (v1)

## Status
Designed 2026-12-20. NOT BUILT. Build only on explicit owner go-ahead.

## Build order
1. Scaffold separate plugin project `ShepardFilter` (plugin.json, Makefile, src/plugin.hpp/cpp, src/ShepardFilter.cpp, res/SVG, LICENSE, .gitignore, docs present).
2. Confirm manifest major = 2 (Rack 2) before any package.
3. Implement params/ports with IDs append-only from start.
4. Implement stereo/mono input normalising (L normalled to R when R unconnected) and stable output behaviour.
5. Implement Shepard filter DSP core (stable, clamped resonance, no NaN/inf).
6. Implement DJ Shepard mode macro (0% center neutral, negative = LP/downward feel, positive = HP/upward feel) and Normal mode.
7. Implement Direction/Rate/Frequency Bias/Resonance/Mix + CV (Mode/Amount convention Off/Attenuator/Attenuverter).
8. Lay out panel in contiguous functional groups; verify tab order.
9. Run mandatory sweeps (bug, accessibility, stability, reliability, code cleanup, safe refinements). Rebuild clean after cleanup/refinements.
10. Build/dist/install hash-verified; copy test build to default test-build location.
11. Update MemoryWrites. Publish GitHub + refresh Battlestation + copy live machine only on explicit owner go-ahead.

## Verification
- Build clean (`make clean && make dist`).
- No warnings treated as ignored if actionable.
- Manual logic checks: mode switch, DJ center neutral, direction reversal, CV off/atten/attenuverter, mono-left input.
- Tab order contiguous.

## Post-build procedure (owner instruction)
- Install to VCV Rack plugin directory.
- Copy/package to test build location and live machine folder.
- Publish to GitHub with cross-platform assets.
- Refresh Battlestation with updated changes; ensure any missing plugins are added.
- Ensure Battlestation releases are cross-platform.
