# Technical architecture — AAX Native proposal

## 1. Target platform

- Primary host: Avid Pro Tools.
- Primary plugin format: **AAX Native**.
- Framework candidate: JUCE with modern C++.
- Initial CPU target: Apple Silicon macOS.
- AAX development requires the appropriate Avid AAX SDK and compliance with its terms. A distributable AAX build also requires the applicable PACE signing workflow. SDKs, certificates and credentials must never be committed to the repository.
- Remote macOS CI is the preferred build path to reduce load and setup on the user's MacBook. The resulting binary still requires installation and validation in Pro Tools on the target Mac.

## 2. Plugin topology

**Main input:** lead vocal, mono or stereo.

**Auxiliary input:** instrumental beat delivered through the AAX sidechain bus.

**Output:** processed vocal only.

The sidechain must be declared using the AAX/JUCE-supported bus configuration and validated in Pro Tools. Do not assume VST3 or AU sidechain routing behaviour is identical to AAX.

## 3. Processing architecture

1. Main vocal input and channel-layout handling.
2. Sidechain beat input and activity detection.
3. Independent vocal and beat analysis taps.
4. Windowing and spectral feature extraction.
5. Temporal smoothing and overlap estimator.
6. Correction target and safety limiter.
7. Dynamic vocal EQ / frequency-selective attenuation.
8. Conservative clarity stage.
9. Bounded glue stage (dynamics and harmonic density).
10. Parallel MIX and output management.
11. Bypass, A/B, metering and UI data handoff.

AUTO FIT is a macro mapping to bounded parameters of the same processing stages. It must not create duplicate processing or bypass manual safety limits.

## 4. DSP design principles

- Use bounded processing and preallocated buffers.
- Avoid allocations, mutex waits, logging, disk access and network calls in the audio callback.
- Smooth control changes to avoid zipper noise.
- Bound maximum attenuation, gain reduction, drive and rate of change.
- Keep detector behaviour deterministic and testable.
- Treat spectral overlap as a useful feature, not proof of perceptual masking.
- Validate phase, latency, transient and stereo trade-offs with measurement and listening.
- Prefer low-latency processing for live tracking; document any quality/latency modes if later introduced.

## 5. Analysis candidates

A short-time Fourier transform (STFT) is a reasonable prototype basis. Window size, hop size, window function, smoothing constants and frequency resolution must be evaluated against latency and transient response.

Potential features:
- vocal magnitude spectrum;
- beat sidechain magnitude spectrum;
- band-wise relative energy;
- temporal persistence of overlap;
- confidence/stability estimate;
- sidechain activity and signal-quality checks.

No final detector formula is selected yet. It must be developed and tested against representative vocal/beat material.

## 6. Dynamic correction candidates

A first prototype can use a bank of smoothed peaking filters or another bounded dynamic-EQ structure. Filter count, centre-frequency mapping, bandwidth, maximum attenuation and attack/release behaviour remain experimental parameters.

Correction is applied to the vocal only. The maximum correction must be conservative and user-adjustable. Clarity and glue stages must have bounded ranges and neutral defaults.

## 7. Parameters and automation

- AUTO FIT
- SPACE
- CLARITY
- GLUE
- MIX
- BYPASS
- A/B or snapshot comparison, subject to AAX host/API support

All continuous parameters need stable IDs, normalized ranges, sensible defaults, host automation support and state persistence. Parameter changes must be safe on the audio thread.

## 8. Real-time and host requirements

- Support mono and stereo main input layouts.
- Declare and validate an optional mono/stereo sidechain input.
- Handle sidechain silence and disconnection.
- Handle changing sample rates and maximum block sizes.
- Report plugin latency to Pro Tools if the selected design introduces it.
- Implement robust bypass, state save/restore and automation.
- Test Pro Tools insert, sidechain routing, session reopen, offline bounce and real-time playback.

## 9. UI communication

The UI should show:
- vocal and beat-reference activity;
- broad spectral information;
- regions where correction is recommended or active;
- AUTO FIT and manual controls;
- sidechain connection/activity state;
- bypass and level-matched A/B workflow.

UI updates must use a thread-safe, non-blocking data exchange pattern. The audio thread must never wait for the UI.

## 10. Validation plan

- Unit tests for detector and filter behaviour.
- Offline test signals: tones, noise, sweeps, impulses and controlled overlaps.
- Real-world test sessions with isolated vocal and beat stems.
- Latency, gain-staging, CPU and denormal checks.
- Listening tests at matched loudness.
- Pro Tools AAX tests on Apple Silicon across common buffer sizes and sample rates.

## 11. Build and delivery

A reproducible remote macOS build pipeline is preferred. The AAX SDK and signing material must be provided through authorized, protected CI configuration; they must not be copied into a public repository. The final AAX binary must be installed and tested in Pro Tools on the target Mac before compatibility or release readiness is claimed.
