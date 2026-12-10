# AudioPlayer TODO

- [ ] Add a dedicated timeline or tempo-map representation when that data needs to be persisted.

## Modes refactor

- [ ] Keep pattern length, source trim, Loop, pattern gain, and pan independent of mode. Length sets the pattern boundary. Loop repeats the trimmed source if it ends before that boundary. Keep component master gain at the bottom of the fixed-width panel shared with the sequencer.
- [ ] Explore Slicer using Vice transient positions. Schedule each attack once at its mapped time, play it at native rate, and shorten or extend the tail between attacks. Evaluate on drums first.
- [ ] Support future Beat Sync warp editing across engines. Persist ordered source-frame / clip-beat marker pairs on the pattern and compile them into the runtime source timeline. Slice markers identify candidate attacks a user can pin to beats. Apply Fit consistently with and without a map. Proposed Fit behavior scales marker beat positions together while preserving source frames.
- [ ] Convert old AudioDeck patterns in the Freestyle importer before handing them to AudioPlayer.

## Playback optimizations

Ordered by expected impact. Confirm the ranking with profiling.

1. [ ] Reuse unchanged pattern processors when rebuilding the controller. Preserve their playback position and envelope state, and apply gain and pan edits to the active processor through an RT-safe update.
2. [ ] Refresh VTime analysis only when its inputs change. Reuse the analysis across playback-setting edits and poll only jobs that are still pending.
3. [ ] Remove synchronous logging from RT seek paths. Publish counters or other diagnostics for the main thread to read.
4. [ ] Render longer slices when ordinary ticks need no playback update. Keep seeks, wraps, pattern switches, and stops at their sample offsets. Render up to known tick offsets and retain the frame budget for tails where the next tick is unknown. Revisit the tail budget if the transport supplies explicit stop and clip-end events.
5. [ ] Add a `kWantsContinuousTicks` flag to pattern processors and combine the flags with OR when building the controller. Select a render callback that dispatches transport updates only on Restart or Jump when no pattern needs continuous ticks. In a mixed controller, check the active processor's flag. Keep clock handling for selection, wraps, playhead updates, and the frame budget.
6. [ ] Bind VTime's looping render callback directly when a slice needs no source-end handling. Keep the source-end limit and silence fill for one-shot playback.
7. [ ] Profile short loops in Audio mode. If voice restarts dominate, use the sample player's loop support while preserving the trim boundary and seek fades.
