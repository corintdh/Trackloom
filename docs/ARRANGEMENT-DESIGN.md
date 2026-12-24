# Trackloom Arrangement Workspace Design

Status: design specification
Theme: Dark with purple accent (#8B5CF6)
Parent: [Interface Design](INTERFACE-DESIGN.md)

## Purpose

The Arrangement workspace is the main song-building area. It organizes tracks and musical material against a shared timeline. It should make the structure of a song understandable at a glance while keeping editing precise.

This document describes intended behavior. It does not claim these interactions are implemented yet.

## Workspace hierarchy

1. **Timeline ruler** — bar and beat positions, loop range, and playhead position.
2. **Track lane area** — one horizontal lane per track, aligned to the ruler.
3. **Track headers** — names, track type, and essential track controls.
4. **Clip area** — audio, MIDI, and automation clips placed on lanes.
5. **Navigation and editing controls** — zoom, horizontal/vertical scrolling, snap, and editing tools.

The timeline should use most of the available width. Track headers should remain readable without consuming too much space.

## Track headers

Each track header should provide:

- Track name, editable by the user.
- A clear track-type indicator (audio, instrument/MIDI, or automation).
- Mute and solo controls.
- Record-arm control where recording is supported.
- A level/track activity hint when useful.

Controls must have distinct active, inactive, focused, and disabled states. Mute, solo, and record-arm must not rely on color alone; use recognizable icons and tooltips. Track selection should be visually distinct from clip selection.

Track height should be adjustable. A compact height should preserve the track name and essential controls; expanded height may reveal additional information.

## Timeline ruler and navigation

- Show bar numbers prominently and beat divisions at useful zoom levels.
- Keep ruler markings aligned with the clip grid.
- Show the playhead as a clear vertical line using the purple accent.
- If a loop range is active, show its boundaries and shaded region without obscuring clips.
- Support horizontal zoom centered around the pointer or current playhead where practical.
- Support horizontal and vertical scrolling without losing track-to-timeline alignment.
- At wide zoom levels, reduce minor grid markings to avoid visual clutter.

The display should adapt to tempo and time signature. Musical positions should remain understandable in bars and beats.

## Clips

### Audio clips

- Display a waveform when waveform data is available.
- Use a subtle track-associated tint with readable waveform contrast.
- Show the clip name when space permits.
- Show a clear selection outline and visible trim edges when selected.
- Preserve the clip's position and duration accurately when zooming.

### MIDI and instrument clips

- Use a distinct visual treatment from audio clips.
- Show a restrained note-pattern preview when practical, not a misleading waveform.
- Make the clip's boundaries and name easy to identify.
- Opening a MIDI clip should lead to its Piano Roll editor.

### Automation clips

- Show an automation curve and control points when implemented.
- Identify the automated parameter.
- Make selection and editing state visible without confusing automation with audio or MIDI content.

## Editing behavior

The design should support these core operations as they are implemented:

- Select a clip without selecting its entire track.
- Move a clip along the timeline and, where supported, between compatible tracks.
- Trim a clip from either edge.
- Duplicate a clip.
- Split a clip at the edit cursor or playhead.
- Delete a selected clip.
- Undo and redo edits.

Snap-to-grid should be visible and easy to toggle. Its resolution should be selectable (for example, bars, beats, and smaller rhythmic divisions). Users should be able to make precise edits without the interface silently changing clip timing.

When an operation is unavailable for a clip type or project state, the UI should communicate that clearly rather than displaying a fake affordance.

## Selection and feedback

- Track selection and clip selection are separate states.
- Selected clips receive a clear outline and restrained accent treatment.
- Dragging should show a preview of the destination before committing when feasible.
- Trimming should show the resulting edge and duration.
- Destructive edits should be undoable; confirmation dialogs should be reserved for actions that cannot reasonably be undone.
- Keyboard focus must remain visible.

## Empty and loading states

An empty project should guide the user toward adding an audio or instrument track without filling the workspace with promotional cards. Empty lanes should still show the timeline grid. Loading or unavailable waveform data should have a neutral placeholder that does not resemble actual audio content.

## Responsive desktop behavior

Trackloom is initially a Windows desktop application. The arrangement should prioritize desktop precision:

- At narrower window widths, keep the timeline usable and allow the browser/mixer panels to collapse.
- Track headers should have a compact mode.
- Do not shrink labels until they become unreadable; prefer hiding secondary controls behind a track menu.
- Keep the ruler and playhead visible during ordinary editing.

## Visual language

- Main background: #111116
- Panel surface: #1A1A22
- Raised surface: #22222D
- Borders: #343442
- Primary text: #F4F2F8
- Secondary text: #A7A3B3
- Purple accent: #8B5CF6
- Purple hover/focus: #A78BFA

Purple should communicate meaningful active or selected states, not decorate every clip. Audio, MIDI, and automation must be distinguishable by shape/content as well as color.

## Implementation order

1. Establish the timeline ruler, track lanes, and track headers.
2. Add track selection and clip selection states.
3. Implement clip rendering from real project data.
4. Add move, trim, split, duplicate, and delete operations with undo/redo.
5. Add snap, zoom, and navigation behavior.
6. Add waveform, MIDI pattern, and automation previews as their underlying data becomes available.

## Open design decisions

The following should be decided with user feedback before implementation is locked:

- Default track colors and whether users can customize them.
- Which track controls stay visible in compact mode.
- Default timeline zoom and grid resolution for a new project.
- Whether the mixer is docked below the arrangement by default or opened as a separate workspace.
