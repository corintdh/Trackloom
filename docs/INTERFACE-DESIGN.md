# Trackloom Interface Design

Status: initial design direction  
Theme: Dark  
Primary accent: Purple

## Related design documents

- [Arrangement Workspace Design](ARRANGEMENT-DESIGN.md) — detailed layout and editing behavior for the main song timeline.
- [Piano Roll Design](PIANO-ROLL-DESIGN.md) — MIDI note editing, piano keyboard, grid, velocity lane, and editing tools.
- [Mixer Design](MIXER-DESIGN.md) — channel strips, meters, faders, inserts, sends, buses, and master output.
- [Instrument Browser Design](INSTRUMENT-BROWSER-DESIGN.md) — instrument search, categories, favorites, audition, and loading.

## Design goals

Trackloom should feel like a focused, modern desktop music-production environment. The interface should be clear at a glance, keep the arrangement central, and use consistent controls across the studio, piano roll, mixer, and plugin windows.

The interface must reflect real application state. A control should not appear interactive until its behavior is implemented.

## Visual system

### Colors

| Token | Value | Use |
|---|---|---|
| Background | `#111116` | Main application background |
| Surface | `#1A1A22` | Main panels and windows |
| Raised surface | `#22222D` | Toolbars, cards, hover surfaces |
| Border | `#343442` | Panel and control boundaries |
| Primary text | `#F4F2F8` | Important labels and values |
| Secondary text | `#A7A3B3` | Supporting labels |
| Muted text | `#777383` | Disabled or low-priority labels |
| Purple accent | `#8B5CF6` | Active controls, selection, playhead, primary actions |
| Purple hover | `#A78BFA` | Hover and focused accent state |
| Purple pressed | `#6D28D9` | Pressed accent state |
| Success | `#34D399` | Successful status |
| Warning | `#FBBF24` | Warnings |
| Error | `#FB7185` | Errors and destructive-action warnings |

Purple is an accent, not a panel fill: use it selectively so selected tracks, active transport states, and important actions are easy to spot.

### Shape and spacing

- Use compact, consistent spacing suited to desktop production workflows.
- Prefer subtle borders and restrained corner rounding over large floating cards.
- Keep text readable at common Windows display scaling settings.
- Use clear hover, focus, selected, disabled, and pressed states.
- Avoid relying on color alone to communicate state; pair color with labels or icons.

## Main studio layout

The first full studio shell is planned around four regions:

1. **Top transport bar** — project title, play, stop, record, tempo, time signature, loop, and transport position.
2. **Left browser** — project assets, instruments, samples, effects, and user content.
3. **Arrangement workspace** — track headers and a time grid for clips, with the playhead and ruler visible.
4. **Bottom mixer** — channel strips, level meters, faders, pan, inserts, sends, and master output.

The arrangement should receive the most screen space. The browser and mixer should be resizable or collapsible so users can prioritize the task at hand.

## Core workspaces

### Arrangement

- Track headers show track name, type, mute, solo, and record-arm state.
- The timeline has a readable bar/beat ruler and clear grid divisions.
- Clips have distinct visual identities and selection outlines.
- The playhead uses the purple accent.
- Track selection must remain distinguishable from clip selection.
- See [Arrangement Workspace Design](ARRANGEMENT-DESIGN.md) for detailed editing behavior.

### Piano roll

- Piano keyboard on the left and a beat grid in the main editing area.
- Notes show pitch and duration through position and width.
- Velocity editing is available in a lower lane.
- Snap/grid resolution and note length controls are visible.
- Selected notes use the purple accent with a visible outline.
- See [Piano Roll Design](PIANO-ROLL-DESIGN.md) for the detailed editor specification.

### Mixer

- Channel strips include track name, meter, fader, pan, mute, solo, and effect slots.
- The master channel is visually distinct without overpowering the other channels.
- Meters use clear level and clipping indications.
- Fader values and pan positions must be readable and adjustable.
- See [Mixer Design](MIXER-DESIGN.md) for channel, routing, effects, and metering behavior.

### Instrument browser

- The left browser provides search, quick destinations, and expandable instrument categories.
- Results show instrument family, useful tags, favorite state, preview, and load actions.
- Preview and load controls must reflect real engine and library state.
- See [Instrument Browser Design](INSTRUMENT-BROWSER-DESIGN.md) for the detailed specification.

### Plugin and instrument windows

- Plugin windows follow the same dark theme and typography.
- Trackloom-owned instruments and effects should share a consistent control style.
- Third-party plugin interfaces may retain their own appearance when hosted.

## Interaction principles

- Primary actions should be visually clear and consistently placed.
- Keyboard focus must be visible.
- Sliders and knobs should expose their current values.
- Destructive actions require clear confirmation or undo support.
- Tooltips should explain unfamiliar controls.
- Resizing panels must not hide essential controls.
- Disabled features should be visibly disabled rather than pretending to work.

## Implementation sequence

1. Apply the dark/purple design tokens to the Milestone 001 audio test window.
2. Build the main studio shell with resizable browser, arrangement, and mixer regions.
3. Implement real transport and track state behind the studio controls.
4. Build the functional piano roll and mixer interactions.
5. Build the instrument browser and connect it to real instrument assets and engine state.
6. Extend the same design system to effects, settings, and plugin management.

## Current scope note

This document defines the visual direction; it is not a claim that the full studio interface or its features have already been implemented. Each feature will be added and tested in stages alongside the audio engine.
