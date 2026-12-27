# VOCAL FIT — initial AAX source

This folder contains the first JUCE-based AAX Native project skeleton.

## What this milestone implements
- AAX-only JUCE plugin target.
- Main vocal input and optional stereo beat sidechain bus.
- Stereo/mono vocal layouts with matching output.
- Sidechain RMS level meter in the editor.
- Initial parameter/state plumbing for AUTO FIT, SPACE, CLARITY, GLUE, MIX and BYPASS.
- Transparent vocal pass-through; the source does not yet alter the vocal signal.

## What is not implemented yet
The controls are currently parameter/UI scaffolding. They do not perform spectral masking analysis, dynamic EQ, clarity processing, glue processing, or automatic fitting. Sidechain visibility and channel mapping must be verified in Pro Tools before DSP work is layered on top.

## Configure
Use a JUCE installation that provides its CMake package and an Avid AAX SDK installation that you are authorized to use.

Example configuration (replace paths with actual local paths):

```sh
cmake -S plugin -B build \
  -DJUCE_DIR=/path/to/JUCE/lib/cmake/JUCE \
  -DJUCE_AAX_SDK_PATH=/path/to/authorized/AAX_SDK
cmake --build build --config Release --parallel 2
```

The AAX SDK is not included in this repository. Do not upload SDK contents or signing credentials to this public repository.

## Validation checklist
1. Confirm Pro Tools discovers the AAX plugin.
2. Confirm the vocal input passes through unchanged.
3. Route the instrumental bus to the plugin's sidechain and confirm the meter responds.
4. Confirm the plugin remains stable with sidechain disconnected.
5. Confirm mono and stereo track behavior.
6. Only after these checks, implement and validate the analysis and correction DSP.
