# Text preview during card resize

Drag the side or bottom border of a Hanging or Floating text card. The saved font stays the same. The wider sheet wraps the paragraph onto fewer lines and the taller sheet reveals subsequent lines. Escape and a rejected size write restore the original reading area. [Sizing contract](../docs/decisions/0018-card-resizing.md)

The virtualized card page reads up to 1,024 UTF-16 units of saved paper text. DirectWrite requests another slice when any part of the last available line still occupies the reading area. The desktop coalesces requests for each entry and snapshot and reads the continuation outside painting. Short labels retain their 128-unit limit. No history conversion is required.

## Visual review

The baseline and updated Production Release were opened with the same synthetic saved bilingual note on a private Windows desktop at 120 DPI. At double size the old Hanging and Floating cards both ended at “meeting tim” with empty paper beneath it. The updated cards complete that sentence, show the Chinese paragraph and both later plans, and end with “final notes.” The original font size, paper insets and toolbar geometry are retained. [Hanging before](resize-paper-evidence/before-hanging-2x.png) · [Hanging after](resize-paper-evidence/after-hanging-2x.png) · [Floating before](resize-paper-evidence/before-floating-2x.png) · [Floating after](resize-paper-evidence/after-floating-2x.png)

At normal size the last visible line fades at the lower edge. The narrow compact overview shows the same Chinese paragraph and the afternoon plan, wrapping to the available width. Reopening restores the enlarged reading area. [Hanging at normal size](resize-paper-evidence/after-hanging-1x.png) · [Floating at normal size](resize-paper-evidence/after-floating-1x.png) · [Compact overview](resize-paper-evidence/after-overview-compact-2x.png)

On the restored Production Release, Find reported one match for “Afternoon” at UTF-16 offset 148. The selected background covered the word in its original paragraph, with 1,265 exact selection-color pixels versus zero before Find opened. [Selected match on enlarged paper](resize-paper-evidence/after-find-afternoon-2x.png)

The final private desktop run measured 95.3 ms from process launch to a visible workspace and 10.0 ms to reopen it from the tray. GDI/USER handles moved from 18/14 to 16/14 after reopening. These are individual observations of showing the window.

## Verification

Run the Windows build workflow with a disposable profile and the normal card regressions.

```powershell
pwsh -File tools/build.ps1 -Action Test -TestRegex '^(P2-02|P3-01|P3-04|P4-04|VIS-02|VIS-03|OPT-05|ARCH-07|FIND-02)[.]' -RequiredTests VIS-03.resized_text_preview
```

The live resize test compared saved text and a saved URL with an independently supplied full-text reference and the old 128-unit prefix. Hanging and Floating matched the full reference at the initial, wider, taller, maximum and restored sizes. The enlarged Floating text drew 10,114 ink pixels versus 7,954 for the short control, then returned to the original 4,583 on shrink. The fixture uses a run of zero-width spaces so a later visible phrase requires another read beyond 1,024 UTF-16 units.

All 45 selected tests passed. The editor recovery case covered a failed frame, a retry, expansion of the submitted draft before the first save frame, an unchanged LF document displayed by Rich Edit as CRLF, and cancellation while the original preview still needed a continuation. The cancelled and unchanged drafts issued zero writes. The storage test exercised inline and external text, a UTF-16 pair across the read boundary, missing data, stale snapshots and end-of-text. The mandatory double-click paste gate, Floating restart, shared drawing recovery, full-history Find and deep match highlighting also passed.

The source-bound [UI checklist](../tests/compatibility/fluent/evidence/resized-paper.json) records the reviewed states. Physical mixed-monitor transitions, high contrast, IME, screen reader and the remaining theme/DPI combinations require an unlocked Windows test desktop. Compare the same saved paragraphs at 1× and 2× across those conditions.
