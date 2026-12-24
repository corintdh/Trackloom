# Trackloom Mixer Design

Status: design specification
Workspace: audio mixing and routing
Theme: Dark with purple accent (`#8B5CF6`)

## Purpose

The mixer controls the levels, stereo placement, processing, and routing of audio tracks. It should make the signal path understandable while providing enough depth for detailed mixing. All visible controls must operate on real audio-engine state when implemented.

## Layout

The mixer is a dockable/resizable workspace and may also appear as a lower panel in the main studio.

- **Mixer toolbar:** mixer view options, meter mode, channel visibility, and routing view.
- **Channel strips:** one strip for each audio or instrument track, plus buses/returns as they are added.
- **Master strip:** dedicated final output channel, visually distinct from regular channels.
- **Detail area:** optional selected-channel inspector for insert effects, sends, and routing when screen space is limited.

Channel strips should be horizontally scrollable. The master channel should remain easy to locate. Users should be able to resize the mixer without making essential controls inaccessible.

## Channel strip anatomy

Each channel strip contains, from top to bottom:

1. Track name and track color/identity.
2. Input/source and routing destination indicators.
3. Insert effect slots.
4. Peak and signal-level meter.
5. Pan control with a centered position indicator.
6. Mute and solo buttons.
7. Volume fader and numeric level readout.
8. Optional output/route summary.

Record-arm and input-monitoring controls belong on record-capable tracks and should be shown only where applicable.

## Level meters

- Meters show the live signal level for the channel.
- Provide a readable scale and clear peak indication.
- Use restrained green/yellow/red zones to communicate level; do not use purple as a substitute for warning colors.
- A clipping/over indicator must be obvious and remain visible long enough to notice.
- Provide a way to reset peak hold.
- Stereo channels show left and right levels separately; mono channels show one meter.
- Meter ballistics and peak-hold behavior should be consistent across channels.
- A stopped or silent channel should show a clear idle state rather than a misleading frozen level.

## Volume faders

- Faders adjust channel gain in decibels, with a numeric readout.
- The fader travel should provide useful precision around common mixing levels.
- Double-clicking a fader or its value may reset it to the documented default (normally 0 dB); this behavior must be consistent.
- Support mouse, keyboard, and accessible focus-based adjustment.
- Avoid abrupt gain changes while audio is playing; parameter changes should be smoothed in the audio engine to prevent clicks.
- The master fader is visually distinct and should be treated carefully; any future automation or safety limits must be explicit.

## Pan controls

- Pan controls position mono signals in the stereo field.
- Stereo tracks may later support balance and stereo-width controls as distinct operations; do not label a balance control as pan.
- Center position is clearly marked.
- Numeric or tooltip feedback shows the current pan position.
- Changes should be smooth and reflected in the audio engine.

## Mute, solo, and monitoring

- Mute silences the channel without deleting or changing its clips.
- Solo auditions the selected channel(s) according to a documented solo policy.
- Multiple soloed channels should behave predictably.
- Solo logic must account for buses, sends, and the master output.
- Input monitoring and record arm are separate states and should never be conflated.
- Active, inactive, and unavailable states must be visually distinct.

## Insert effects

- Each channel has an ordered insert-effect chain.
- Effects process audio in the displayed order.
- Users can add, remove, bypass, reorder, and open an effect.
- Each slot displays the effect name and bypass state.
- Missing or failed plugins should be clearly identified without silently changing the project.
- Trackloom effects should use a consistent native interface; third-party plugins may display their own editor windows.
- The initial mixer design reserves space for inserts, but actual plugin hosting is a later implementation milestone.

## Sends, buses, and routing

- Sends route a controllable amount of a channel's signal to a bus or return channel.
- A send exposes its destination, level, and pre/post-fader mode.
- Buses combine signals and can have their own inserts, fader, meter, and output routing.
- Routing should be represented clearly enough to understand where audio goes.
- Prevent invalid routing cycles in the audio graph.
- Show missing destinations and unavailable routes as explicit errors.
- Start with a simple default route to the master; introduce advanced routing progressively.

## Master channel

- The master strip represents the final mix output.
- It has stereo metering, peak hold, clipping indication, and a master fader.
- Master inserts process the final signal and display their order.
- The output device and channel mapping are configured in audio settings, not hidden in the mixer.
- The master strip remains visible or quickly reachable when navigating a wide mixer.

## Workflow and interaction

- Selecting a channel makes its details available without changing its audio state.
- Dragging a fader or pan control updates the displayed value continuously.
- Tooltips explain unfamiliar controls.
- Keyboard shortcuts may be added for mute, solo, and channel navigation; shortcuts must not conflict with text entry.
- Undo/redo should cover meaningful mixer parameter and routing changes.
- Provide clear confirmation for destructive routing or effect removal when undo is not sufficient.
- Channel names and values remain readable at common Windows display scaling settings.

## Accessibility and visual states

- Preserve Trackloom's dark palette and use purple for selection and active focus, not as the only signal-level cue.
- Use text, icons, and shapes in addition to color for mute, solo, bypass, and clipping states.
- Provide visible keyboard focus and useful accessible labels for controls.
- Keep fader values and pan positions available as text, not only through visual position.

## Implementation sequence

1. Define channel, bus, send, insert-chain, gain, pan, mute, solo, and meter data models.
2. Build channel-strip layout and static controls with real value readouts.
3. Connect faders, pan, mute, and solo to the audio engine with smoothing.
4. Add live peak/RMS metering and peak-hold reset.
5. Add insert-chain management and plugin editor integration.
6. Add buses, sends, routing visualization, and project persistence.
7. Test routing, solo behavior, clipping indication, and automation interactions.

## Scope note

This document describes the intended mixer design. It does not claim that the mixer, effects chain, routing graph, or metering is already implemented. These capabilities will be developed and verified in stages after the initial audio-output milestone.
