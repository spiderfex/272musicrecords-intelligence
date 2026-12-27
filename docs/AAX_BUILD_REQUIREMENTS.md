# AAX Native build prerequisites

This project targets **AAX Native on macOS**. The repository is public, so proprietary SDK material and signing credentials must remain outside version control.

## Required before a real build can run
- A compatible JUCE release and its required modules.
- The Avid AAX SDK obtained under Avid's applicable developer terms.
- A local or CI build environment configured to expose the SDK to JUCE's AAX target.
- Any signing and validation setup required by the intended distribution channel.

## Repository and CI policy
- Do not commit the AAX SDK, SDK archives, private certificates, signing keys, passwords, or access tokens.
- CI may use protected secrets or an authorized runner to access dependencies, but secrets must never be printed in logs or copied into build artifacts.
- A build artifact is not considered release-ready merely because compilation succeeds. Validate installation, sidechain bus exposure, automation, preset/state recall, and audio behavior in Pro Tools on a supported Mac.

## Current state
There is not yet a plugin source project in this repository. Therefore an AAX build cannot run at this stage. The first code milestone is to add the JUCE plugin project and verify the vocal input plus beat sidechain in Pro Tools before implementing the spectral processor.
