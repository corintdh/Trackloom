# Trackloom Piano Roll Design

Status: design specification
Workspace: MIDI note editor
Theme: Dark with purple accent (`#8B5CF6`)

## Purpose

The piano roll is where users create and edit musical performances as MIDI notes. It must make pitch, timing, note length, and note velocity easy to understand and edit. It is an editor for MIDI data; it does not itself produce sound. The selected instrument or track plays the notes.

## Layout

The piano roll opens as a dedicated workspace or an expanded editor below the arrangement. Its main regions are:

1. **Editor toolbar** — selected pattern/clip name, snap resolution, note length, tool mode, quantize, and undo/redo.
2. **Piano keyboard** — fixed vertical strip on the left showing note names and octave labels.
3. **Note grid** — horizontally scrollable time grid and vertically scrollable pitch range.
4. **Velocity lane** — resizable lower lane showing one velocity stem per note.
5. **Status/readout area** — contextual pitch, start position, duration, and velocity for the selected note(s).

The keyboard remains aligned with the note grid while scrolling. The toolbar and velocity lane should remain accessible when practical.

## Time and pitch grid

- Horizontal position represents musical time; vertical position represents pitch.
- The ruler displays bars and beats, with finer subdivisions when zoomed in.
- Vertical grid lines distinguish bar lines, beats, and subdivisions.
- Horizontal rows represent semitones; octave boundaries and C notes are easier to identify.
- The grid supports horizontal and vertical scrolling.
- Horizontal and vertical zoom should preserve the user's editing focus where possible.
- Grid density must adapt to zoom so labels do not overlap.

## MIDI notes

- Notes appear as rounded rectangular blocks spanning their start time, pitch, and duration.
- Note color follows the track's identity; selected notes use the Trackloom purple accent and a clear outline.
- Notes must remain distinguishable from the grid at all supported zoom levels.
- Overlapping notes at the same pitch must remain selectable and editable.
- Note labels may appear when there is enough room, but should not clutter short notes.
- Muted or inactive notes, if supported later, need a separate visual treatment that does not rely on color alone.

## Editing tools and behavior

### Select tool
- Click a note to select it.
- Shift-click or drag selection selects multiple notes.
- Clicking empty grid space clears selection unless a modifier is held.
- Selected notes can be moved by dragging.
- Dragging a note's left or right edge changes its start or end; resizing must respect the active snap setting.
- Modifier-assisted movement may temporarily bypass snapping.

### Draw tool
- Click or drag in empty grid space to create a note.
- Dragging horizontally while creating a note sets its duration.
- The created note uses the current default note velocity.
- New notes snap to the active grid unless snapping is disabled.

### Erase tool
- Clicking a note deletes it.
- Deletion must be undoable.

### Note editing
- Moving vertically changes pitch by semitone steps.
- Moving horizontally changes note start time.
- Resizing changes duration without changing pitch.
- Multi-note edits preserve relative timing and pitch differences.
- Copy, paste, duplicate, and delete should operate on the current selection.
- Undo and redo are essential for note editing.

## Velocity lane

- Each note has a corresponding velocity stem aligned to its horizontal start position.
- Stem height represents MIDI velocity (1–127).
- Selecting a note highlights its stem.
- Dragging a stem adjusts velocity; multi-selection editing should be supported.
- The lane can be resized or collapsed without losing note data.

## Toolbar controls

The toolbar should provide:

- **Snap/grid:** Off, bar, beat, and useful subdivisions such as 1/2, 1/4, 1/8, 1/16, and triplet variants where supported.
- **Default note length:** common musical values plus last-used length.
- **Quantize:** applies timing correction to selected notes, with a clear indication of the chosen grid.
- **Tool mode:** Select, Draw, and Erase.
- **Undo/redo:** visible and available through standard keyboard shortcuts.
- **Zoom:** horizontal and vertical controls, with fit-to-content where useful.

Do not show controls as active until their behavior is implemented.

## Keyboard and accessibility

- Clicking a piano key auditions that pitch when the track's instrument is available.
- Optional computer-keyboard note entry can be added after the core editor works.
- Tooltips explain unfamiliar controls.
- Keyboard focus and selected notes must be visually clear.
- Important state must not be communicated by color alone.
- Note names and values should remain readable at common Windows display scaling settings.

## Performance and editing reliability

- Editing must remain responsive with dense MIDI patterns.
- Scrolling and zooming should not unexpectedly move notes.
- Drag operations should update the visible note while preserving a stable edit target.
- Every destructive edit should be undoable.
- MIDI note data must remain separate from the visual rendering so the editor can be tested independently.

## Implementation sequence

1. Define a MIDI note data model (pitch, start time, duration, velocity, and selection identity).
2. Render the keyboard, ruler, and time/pitch grid.
3. Add note creation, selection, movement, and resizing.
4. Add snap settings, erase, and undo/redo.
5. Add the velocity lane and multi-note editing.
6. Connect note playback to the instrument/audio engine.
7. Add quantize, copy/paste, auditioning, and workflow refinements.

## Scope note

This document defines intended design and behavior. It does not mean the piano roll is already implemented. The editor will be built and tested in stages, and MIDI playback depends on a working instrument and audio-engine connection.
