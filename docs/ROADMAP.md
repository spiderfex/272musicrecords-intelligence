# Development roadmap — VOCAL FIT AAX

Status labels: **Planned**, **In progress**, **Validated**, **Blocked**.

## Phase 0 — Product and AAX architecture
**Status: In progress**

- [x] Define vocal main input plus beat sidechain topology.
- [x] Confirm Pro Tools AAX Native as the primary target.
- [x] Define AUTO FIT plus SPACE, CLARITY, GLUE and MIX controls.
- [x] Establish real-time DSP and remote-build constraints.
- [ ] Confirm access to the Avid AAX SDK and applicable signing requirements.
- [ ] Select and pin JUCE version; establish a reproducible remote macOS build.

**Exit criteria:** reviewed AAX specification and a reproducible empty AAX project.

## Phase 1 — V0.1: AAX shell and signal routing
**Status: Planned**

- [ ] Create minimal JUCE AAX Native plugin shell.
- [ ] Receive vocal main input and beat sidechain in Pro Tools.
- [ ] Validate mono/stereo layouts and missing-sidechain behaviour.
- [ ] Add parameter state and Pro Tools automation.
- [ ] Build and load the unsigned/development target where permitted by the SDK workflow.

**Exit criteria:** stable AAX plug-in loads in Pro Tools and correctly receives both signals.

## Phase 2 — V0.2: analysis
**Status: Planned**

- [ ] Implement independent vocal and beat spectral analysis.
- [ ] Define and document overlap features.
- [ ] Add temporal persistence, smoothing and confidence checks.
- [ ] Create test fixtures with known spectral conflicts.

**Exit criteria:** analysis is stable, measurable and does not disrupt audio.

## Phase 3 — V0.3: SPACE processing
**Status: Planned**

- [ ] Implement bounded dynamic EQ on the vocal.
- [ ] Add correction depth and smoothing.
- [ ] Add safe bypass and matched-level comparison.
- [ ] Validate artefacts, latency and transient response.

**Exit criteria:** audible improvement in selected cases without unacceptable tonal damage.

## Phase 4 — V0.4: CLARITY, GLUE and AUTO FIT
**Status: Planned**

- [ ] Implement source-dependent clarity controls.
- [ ] Implement restrained glue dynamics and harmonic density.
- [ ] Add AUTO FIT macro mapping to the same bounded stages.
- [ ] Add MIX and A/B controls.
- [ ] Validate automation, state persistence and edge cases.

**Exit criteria:** the macro is simple, manual controls remain predictable, and the producer retains control.

## Phase 5 — V0.5: production UI
**Status: Planned**

- [ ] Create 272MusicRecords visual identity.
- [ ] Add clear signal and correction visualization.
- [ ] Add sidechain status and accessible controls.
- [ ] Complete scaling and usability pass.

**Exit criteria:** interface is readable, responsive and communicates DSP behaviour accurately.

## Phase 6 — V1.0: release readiness
**Status: Planned**

- [ ] Pro Tools compatibility and regression testing.
- [ ] Performance, stability and session-recall testing.
- [ ] Dependency and licensing audit.
- [ ] AAX signing, installer and macOS notarization plan.
- [ ] User documentation and support process.
- [ ] Commercial, trademark and distribution review.

**Exit criteria:** repeatable release build with documented compatibility and known limitations.
