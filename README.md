# Trackloom

An open-source, cross-platform digital audio workstation.

## Current milestone: 001 — First Sound

The first application is a small Windows desktop audio test. It provides a dark interface with Trackloom's purple accent, a start/stop tone button, a frequency control, and an output-level control. It generates a real sine wave through the selected audio output.

This is an audio-engine smoke test, not the complete DAW interface yet.

## Build on Windows

### Requirements

- Visual Studio 2022 Community or newer with **Desktop development with C++**
- Windows 10/11 SDK
- CMake 3.22 or newer
- Git for Windows
- Internet access for the first configure (JUCE is fetched from its official repository)

### Configure and build

Open a **Developer PowerShell for Visual Studio** or a regular PowerShell with the Visual Studio C++ tools available:

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```

Run the application:

```powershell
.\build\Trackloom_artefacts\Release\Trackloom.exe
```

The first configure downloads JUCE 8.0.6. The first Windows build has not yet been verified on a developer machine; please report any compiler or configuration errors so they can be fixed.

## Design

Trackloom's dark theme and purple accent palette, along with the planned studio layout, are documented in [docs/INTERFACE-DESIGN.md](docs/INTERFACE-DESIGN.md).

Detailed workspace specifications:
- [Arrangement Workspace](docs/ARRANGEMENT-DESIGN.md)
- [Piano Roll](docs/PIANO-ROLL-DESIGN.md)
- [Mixer](docs/MIXER-DESIGN.md)
- [Instrument Browser](docs/INSTRUMENT-BROWSER-DESIGN.md)

## Project direction

Trackloom is being developed in stages. The first milestone validates real audio output. Later milestones will add the studio workspace, arrangement timeline, browser, mixer, piano roll, instruments, effects, and plugin hosting.
