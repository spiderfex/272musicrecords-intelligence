# Product specification — 272MusicRecords VOCAL FIT

## 1. Product purpose

Help a producer make a recorded lead vocal sit naturally inside an already-produced instrumental beat with a simple, explainable workflow. The plugin compares the vocal with a beat reference and applies restrained, controlled corrections to the vocal only.

The product is designed first for Avid Pro Tools users working in rap, trap, pop and melodic-vocal productions.

## 2. User workflow

1. Insert VOCAL FIT on the vocal track.
2. Route the instrumental beat to the plugin's AAX auxiliary sidechain input.
3. Press or enable AUTO FIT to analyze the vocal and beat.
4. Adjust the main amount control to choose how strongly the suggested correction is applied.
5. Use the individual controls when more direction is needed.
6. Compare bypass and processed audio at matched loudness.

The beat is a reference signal only. The plugin outputs the processed vocal, not a vocal/beat mix.

## 3. Interface and controls

### Main control
- **AUTO FIT:** one macro control for overall correction strength. It coordinates the analysis-driven tonal correction and restrained glue processing. It must not hide or override user-set safety limits.

### Manual controls
- **SPACE:** controls the amount of frequency-selective dynamic correction intended to reduce vocal/beat competition.
- **CLARITY:** adjusts a conservative vocal-presence/definition stage. It must not apply a fixed boost regardless of source material.
- **GLUE:** controls subtle, bounded dynamics and harmonic density to help the vocal feel cohesive. It must not promise perceptual blending in every mix.
- **MIX:** parallel blend between the unprocessed and processed vocal.
- **BYPASS / A-B:** reliable comparison controls.
- **SIDECHAIN status:** clearly shows whether the beat reference is connected and active.

AUTO FIT and the manual controls must remain understandable and predictable. The macro should coordinate the same underlying processors, not stack a second hidden chain on top of them.

## 4. MVP requirements

### Analysis
- Analyze the vocal main input and beat sidechain independently.
- Provide stable, smoothed spectral information.
- Identify candidate frequency overlap; do not present spectral overlap as definitive proof of audible masking.
- Handle absent, silent or disconnected sidechain gracefully.
- Avoid reacting aggressively to short transients or pauses.

### Processing
- Apply bounded, frequency-selective dynamic attenuation to the vocal.
- Keep clarity processing source-dependent and conservative.
- Implement restrained glue processing with bounded gain reduction and harmonic drive.
- Provide global AUTO FIT and independent manual controls.
- Smooth all control changes and prevent clicks, pumping and unstable gain modulation.
- Include reliable bypass and parallel MIX.

### Reliability
- No memory allocation, blocking locks, file I/O, network calls or unpredictable operations on the real-time audio thread.
- Handle mono and stereo vocal layouts.
- Handle sample-rate and block-size changes safely.
- Report and document latency accurately.
- Save and restore all parameter states and support Pro Tools automation.

## 5. Out of scope for the first prototype

- Claims that the plugin learns a user's taste or trains itself.
- Cloud processing or account-based activation.
- Automatically mastering the complete mix.
- Guaranteed improvement on every vocal/beat pair.
- Replacing the producer's listening judgement.

## 6. Success criteria

The prototype is useful only if controlled listening tests show that it can reduce audible competition in relevant passages while preserving vocal body, intelligibility, natural dynamics and transients. It must remain stable in Pro Tools, avoid obvious tonal holes or pumping, and behave safely when the sidechain is absent.

## 7. Product positioning

An original 272MusicRecords AAX vocal/beat integration assistant: one AUTO FIT macro plus direct SPACE, CLARITY, GLUE and MIX controls. The interface should make the complex work approachable without misrepresenting what the DSP can detect.
