# Move a Floating card during text editing

Drag the free space in the Floating header to move the card with its editor. Releasing the header commits the monitor-relative layout. Editing stays in the same Rich Edit field. Dragging inside the field still selects text. [Inline editing contract](../docs/decisions/0015-inline-text-editing.md)

## Visual review

The Production Release opened a Quick Note from the tray command on a private Windows desktop with a disposable profile. The draft read “Finish the draft here.” and “the” was selected. The fixture sent a header press followed by a movement of 116 DIP right and 64 DIP down. Each image pairs the position at press on the left with the position while held on the right. The paper and editor HWNDs were captured separately and composited at their measured screen positions against a neutral background.

Before the fix, the paper in both frames occupies the same upper-left corner. The owner remained at (810, 440) px, and the editor inset remained at (825, 495) px during the drag and after release. [Before](editor-move-evidence/before-motion.png)

With the fix at 120 DPI, the paper moved from (810, 440) to (955, 520) px. The editor kept its 15 px left and 55 px top insets. The second frame shows the same blue selection on “the,” the complete sentence and both footer actions. The release frame matched the held frame pixel for pixel. SQLite stored the new position (764, 416) in monitor-relative DIP and kept the original snapshot ID. [After](editor-move-evidence/after-motion.png)

The focused Rich Edit HWND and its undo availability survived the move. Canceling a second drag with `WM_CANCELMODE` restored both windows to the first drop location. Typing an exclamation mark there appended it to the draft. Opening a second Quick Note reused the editor and field HWNDs. The first and second tray-command-to-visible-editor samples measured 40.2 ms and 4.7 ms. GDI/USER counts were 78/72 before and during the move, 84/72 after release and 85/75 with both notes open.

## Verification

All 37 selected CTest cases passed, including the mandatory Hanging paste regressions, Quick Note, Floating desktop, pencil controls and both UI scanner cases. The Floating desktop test selected text by dragging the native field, then moved its header over an open rope. The record stayed Floating with the same saved snapshot, rope order and clipboard sequence. Escape, a simulated capture-loss notification (`WM_CAPTURECHANGED`) and a rejected SQLite placement restored the paper and editor together. The fixture retried the move and reopened the card at its committed position. The Quick Note test used real pointer input and verified that Escape during a drag left the draft selected and ready for typing.

The restored Production Release dispatched one shortcut and pasted once into the selected Edge and custom-editor fields, on both first open and reopen. Edge read-only, password, changed-target and interrupted-gesture cases each recorded zero pastes.

For the interactive regression, use an unlocked Windows test desktop with exclusive foreground input.

```powershell
& ./tools/build.ps1 -Action Test -Interactive -RequiredTests P3-01.floating_surface,P3-03.floating_desktop,INLINE-04.pencil_controls,NOTE-01.quick_note
```

To check physical mixed DPI, drag the selected draft across differently scaled monitors, release and continue typing in the active IME. Repeat with Windows high contrast and a screen reader, and check the localized header in both languages at 96, 120, 144 and 192 DPI.
