# Instrument Browser Design

Status: interface specification; not yet implemented
Theme: Trackloom dark theme with purple accent

## Purpose

The Instrument Browser is the place to discover, audition, favorite, and load instruments onto a track. It should make a growing sound library easy to navigate without forcing users to know technical plugin names.

## Panel layout

The browser lives in the left side of the studio and can be resized or collapsed. Its header contains the title **Instruments**, a search field, and a compact filter control. The content below is a scrollable category-and-results area.

Suggested desktop structure:

1. Header: Instruments title and optional close/collapse control.
2. Search: full-width field with placeholder "Search instruments…"; clear button appears when text is entered.
3. Quick destinations: All Instruments, Favorites, and Recently Used.
4. Instrument categories: expandable groups with a category icon, name, and item count.
5. Results: compact rows or cards for the selected category/search.

## Categories

Use clear musical groupings. Initial categories:

- **Synthesizers** — Leads, Basses, Pads, Plucks, Arpeggios, Textures.
- **Keys** — Acoustic Piano, Electric Piano, Organ, Clavinet, Mallets.
- **Strings** — Violin, Viola, Cello, Ensemble, Synth Strings.
- **Guitars** — Acoustic, Electric Clean, Electric Distorted, Nylon.
- **Bass** — Electric Bass, Upright Bass, Synth Bass.
- **Winds & Brass** — Flute, Clarinet, Saxophone, Trumpet, Trombone, Horns.
- **Drums & Percussion** — Drum Kits, Kick, Snare, Hats, Cymbals, Percussion.
- **World & Orchestral** — Plucked World Instruments, Folk, Choir, Orchestral Colors.

A single instrument may carry multiple searchable tags, but it should have one primary category so browsing remains predictable.

## Instrument result row

Each result should show:

- Instrument name.
- Short instrument family/type label.
- Optional descriptive tags (for example: Warm, Bright, Acoustic, Vintage).
- Favorite toggle.
- Preview control.
- Load action or a clear selected state.

Keep rows compact so many sounds are visible at once. Use purple for the active category, keyboard focus, selected instrument, and primary action—not as a large background fill.

## Search and filtering behavior

- Search matches instrument names, category names, and tags.
- Search updates results as the user types.
- Search is case-insensitive and ignores leading/trailing spaces.
- The selected category and search query work together.
- An empty search in All Instruments shows the complete available library.
- An empty category shows a helpful message rather than a blank panel.
- A no-results state offers a clear way to clear the search or change category.
- Favorites and Recently Used are quick destinations, not separate instrument types.

## Audition and loading

Preview plays a short audition without replacing the currently selected track instrument. Preview must use the actual instrument asset/engine once implemented; the interface must not imply that a sound is playable when it is only a placeholder.

Load assigns the chosen instrument to the selected instrument track. If loading replaces an existing instrument, preserve the current state for undo and avoid silently discarding user edits.

For instruments that are still being downloaded or initialized, show a clear loading state and prevent duplicate load requests.

## Empty, unavailable, and error states

- Empty library: explain that no instruments are installed yet and provide the next available way to add content.
- No search results: show the query and a clear-search action.
- Missing asset: identify the unavailable instrument and offer a retry or remove-from-library action.
- Preview/load error: show a concise message and keep the rest of the browser usable.

## Keyboard and accessibility

- Search can receive keyboard focus immediately through a documented shortcut.
- Up/down arrows move through results; Enter loads the focused result when appropriate.
- Space triggers preview only when focus is on the preview control.
- Favorite controls have accessible names and do not steal row selection unexpectedly.
- Focus indicators, text contrast, and selected states must remain clear without relying on color alone.

## Initial implementation sequence

1. Build the browser panel layout, category navigation, search field, and result list using a small built-in catalog of clearly labeled placeholder entries.
2. Implement category selection, live text filtering, favorites, and recently used state.
3. Connect preview to the real instrument/audio engine.
4. Connect Load to instrument-track assignment and undo.
5. Add library management, user presets, and third-party instrument discovery later.

## Scope and honesty

This document is a design specification. It does not mean the browser, catalog, audition, or instrument loading is already implemented. The first UI milestone may use sample catalog metadata, but preview and load controls must be disabled or clearly marked until their real behavior exists.
