# 272MusicRecords VOCAL FIT

**Target:** AAX Native for Pro Tools on macOS (Apple Silicon).

VOCAL FIT is designed to help a lead vocal sit more clearly in a finished instrumental. The vocal is the main input; the beat is supplied to the plugin through the host's auxiliary sidechain input. The plugin outputs the processed vocal only.

## Workflow
1. Insert VOCAL FIT on the lead-vocal track.
2. Route the instrumental bus to the plugin's sidechain input.
3. Use **AUTO FIT** for a conservative starting point.
4. Refine with **SPACE**, **CLARITY**, **GLUE** and **MIX**.
5. Compare using bypass and A/B at matched loudness.

## Product principles
- Transparent, controllable DSP; no unsupported AI or automatic-mixing claims.
- Detect spectral competition as a clue, not proof of audible masking.
- Preserve the vocal's natural tone and dynamics.
- Make the amount of processing adjustable and easy to bypass.

## Project status
**Initial source skeleton added — not yet built or host-validated.** The repository now contains a JUCE AAX project scaffold with a vocal input, optional beat sidechain bus, sidechain level meter, and parameter/UI scaffolding. It currently passes the vocal through unchanged; spectral analysis and corrective DSP are not implemented. No compiled AAX plugin is available yet.

The first implementation milestone is now represented in source. Next, configure the licensed AAX SDK and JUCE build environment, compile the AAX target, and verify sidechain routing in Pro Tools. DSP features follow only after that host-level routing is confirmed.

## Build prerequisites
An AAX build requires the Avid AAX SDK and a compatible JUCE setup configured for the AAX format. SDK files and any signing credentials must be obtained and configured by an authorized developer; they are not included in this public repository. See [AAX build prerequisites](docs/AAX_BUILD_REQUIREMENTS.md).

## Documentation
- [Product specification](docs/PRODUCT_SPEC.md)
- [Technical architecture](docs/TECHNICAL_ARCHITECTURE.md)
- [Roadmap](docs/ROADMAP.md)
- [Decision log](docs/DECISIONS.md)
- [AAX build prerequisites](docs/AAX_BUILD_REQUIREMENTS.md)
- [Initial plugin source and build guide](plugin/README.md)

## Public repository notice
This repository is public. Do not commit credentials, access tokens, private signing keys, customer audio, personal data, or AAX SDK files unless their licence explicitly permits redistribution.

## Licensing
No project open-source licence has been selected. Do not assume this repository grants permission to reuse, redistribute, or commercialize its contents. Review all third-party dependency licences before distribution.
