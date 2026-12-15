# ToneForge

AI-assisted guitar tone engineering. A C++ / JUCE guitar audio application that processes live input in real time, with the long-term goal of analysing a reference tone and suggesting an effect chain that approximates it.

> **Status: work in progress.** The real-time audio core works. The AI tone-matching part is planned, not implemented yet.

## What works today

- Standalone audio application built with C++ and the JUCE framework
- Real-time audio input/output handling and signal routing
- Initial audio processing pipeline with adjustable gain
- Native build environment on Linux using CMake and Ninja

## Roadmap

- [ ] Modular DSP architecture for guitar effects (distortion, EQ, compression, modulation)
- [ ] Audio feature extraction (frequency distribution, amplitude, dynamics, spectral features)
- [ ] Tone characterisation from reference recordings
- [ ] Automated effect-chain selection and ordering
- [ ] Parameter optimisation by comparing processed output to a reference tone
- [ ] Machine learning integration for tone matching

## Tech stack

C++, JUCE, CMake, Ninja, Linux, Git. Python is planned for analysis prototypes.

## Build

JUCE is included as a git submodule, so clone with:

```bash
git clone --recurse-submodules https://github.com/akhkhazuundercover/ToneForge.git
cd ToneForge
cmake -S . -B build -G Ninja
cmake --build build
```

Requires a C++ compiler, CMake, Ninja and the usual JUCE Linux dependencies (ALSA, X11, FreeType, etc.). See the JUCE documentation for the full list.

## Author

Mohamed Amine Zhioua, software engineering student (GLSI, ISIGK, Tunisia). Interested in audio software development.
