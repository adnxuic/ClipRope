# Choose the collecting rope when the workspace closes

Under **Global settings → Ropes**, **Return to main when the workspace closes** defaults on. Select an ordinary rope, close the workspace and copy a new item. The item belongs to `main`, and the next open shows `main`. Turn the setting off to keep collecting on the selected rope and return to it on the next open. A copy already observed before closure keeps its original destination. If a required collector write fails, the workspace stays visible on its original rope for retry.

## Visual review

The baseline Production Release showed two rows on the Ropes page at 120 DPI. The capacity field contained 100 and the switch for publishing a rope's first card was on. The English and Chinese captures below come from separate disposable profiles with capture paused on private Windows desktops.

[English baseline](rope-close-evidence/before-en-US.png) · [Chinese baseline](rope-close-evidence/before-zh-CN.png)

The Qualification Release adds one row below those two controls. In both 860 DIP captures its switch lines up with the previous switch. At the minimum width of 680 DIP, the localized description wraps to two lines. The checked switch has a filled track and its thumb on the right. The unchecked switch has an outlined track and its thumb on the left. When SQLite rejected an attempt to re-enable the switch, the row kept the unchecked thumb and showed the save error under the label. Removing the rejection and sending Space restored the checked thumb and description.

[English page](rope-close-evidence/after-en-US.png) · [Chinese page](rope-close-evidence/after-zh-CN.png) · [English states](rope-close-evidence/states-en-US.png) · [Chinese states](rope-close-evidence/states-zh-CN.png)

The minimum-width series covers English and Chinese in light, dark and high-contrast preview palettes at 96, 120, 144 and 192 design DPI. Each panel is a cropped capture of the same native row, scaled to a common width for comparison. Across the 24 windows the gap between the description and switch measured 16 DIP. The dark theme kept the switch outline and light text legible. The high-contrast preview showed a yellow checked track on black in every panel. The actual monitor reported 120 DPI.

[English matrix](rope-close-evidence/matrix-en-US.png) · [Chinese matrix](rope-close-evidence/matrix-zh-CN.png)

## Opening time and resources

The fixture ran on Windows build 26300, Intel Core i7-13650HX. It opened Settings through the tray command, selected Ropes and requested an immediate repaint. Each timing measures those three operations. The second and third timings follow an intervening close. Counts are GDI/USER objects in the ClipRope desktop process immediately after each repaint. The table compares the light 120 DPI windows.

| Release and locale | First, second, third open (ms) | GDI/USER objects in opening order |
| --- | --- | --- |
| Baseline Production, English | 104.1, 53.6, 49.4 | 63/76, 64/76, 65/76 |
| Baseline Production, Chinese | 185.0, 47.3, 47.4 | 63/76, 64/76, 65/76 |
| Qualification, English | 100.6, 56.0, 50.3 | 63/79, 64/79, 65/79 |
| Qualification, Chinese | 108.7, 55.6, 50.7 | 63/80, 64/80, 65/80 |

Across all 24 rendered conditions, first openings ranged from 90.8 to 336.8 ms. Repeat openings ranged from 44.9 to 74.8 ms. The separate localization regression observed 132 GDI and 112 USER objects both before and after 40 language changes.

<details>
<summary>Qualification opening samples by locale, theme and design DPI</summary>

| Condition | First, second, third opening (ms) | GDI/USER counts |
| --- | --- | --- |
| en-US-contrast-120 | 107.2, 53.5, 53.4 | 63/80, 64/80, 65/80 |
| en-US-contrast-144 | 90.8, 52.5, 51.3 | 52/70, 61/78, 62/78 |
| en-US-contrast-192 | 119.6, 50.7, 56.2 | 63/80, 64/80, 65/80 |
| en-US-contrast-96 | 99.5, 59.2, 53.6 | 63/80, 64/80, 65/80 |
| en-US-dark-120 | 105.9, 55.6, 53.1 | 63/79, 64/79, 65/79 |
| en-US-dark-144 | 129.7, 56.9, 59.7 | 60/77, 61/77, 62/77 |
| en-US-dark-192 | 140.3, 58.9, 62.5 | 63/79, 64/79, 65/79 |
| en-US-dark-96 | 138.1, 59.0, 53.4 | 63/78, 64/78, 65/78 |
| en-US-light-120 | 100.6, 56.0, 50.3 | 63/79, 64/79, 65/79 |
| en-US-light-144 | 125.2, 59.4, 59.3 | 60/77, 61/77, 62/77 |
| en-US-light-192 | 148.7, 62.1, 65.5 | 63/79, 64/79, 65/79 |
| en-US-light-96 | 135.8, 55.9, 53.2 | 63/80, 64/80, 65/80 |
| zh-CN-contrast-120 | 97.1, 51.1, 59.9 | 63/78, 64/78, 65/78 |
| zh-CN-contrast-144 | 116.1, 71.3, 68.2 | 60/77, 61/77, 62/77 |
| zh-CN-contrast-192 | 114.5, 74.8, 66.9 | 63/79, 64/79, 65/79 |
| zh-CN-contrast-96 | 97.2, 61.8, 63.2 | 63/78, 64/78, 65/78 |
| zh-CN-dark-120 | 98.8, 55.9, 50.7 | 63/79, 64/79, 65/79 |
| zh-CN-dark-144 | 219.9, 46.2, 47.2 | 60/78, 61/78, 62/78 |
| zh-CN-dark-192 | 253.2, 58.5, 60.0 | 63/79, 64/79, 65/79 |
| zh-CN-dark-96 | 336.8, 49.3, 44.9 | 63/78, 64/78, 65/78 |
| zh-CN-light-120 | 108.7, 55.6, 50.7 | 63/80, 64/80, 65/80 |
| zh-CN-light-144 | 260.1, 61.1, 53.2 | 60/77, 61/77, 62/77 |
| zh-CN-light-192 | 263.7, 61.8, 59.5 | 63/78, 64/78, 65/78 |
| zh-CN-light-96 | 302.8, 54.4, 47.3 | 63/78, 64/78, 65/78 |

</details>

## Checks

The preference-storage fixture covers the initial value on v11, saving a disabled preference, reopening, SQLite backup/restore and global reset. The localized Settings fixture exercises the enabled and disabled states, queries the native Toggle pattern in each language and injects a rejected preference write before retrying. Both `I18N-04.desktop` and `ROPES.default_memory_location` passed on the Qualification Release. The catalog validator checked all 424 translation keys in each language and the UI source scanner passed for 238 production files.

The interactive gate passed all 41 selected CTest cases and restored the Production Release. Its Hanging double-click pasted exactly once into the selected Edge field and custom-editor field on first open and reopen. Edge read-only, password, changed-target and interrupted-gesture cases recorded zero pastes. The local `build/test-receipt.json` recorded the successful interactive run and Production executable SHA-256 `eee8e0ada4d4d8dbdbc47c0a3171186c62006ad028bdb7e692c3c5beb20a1039`.

After restoration, a separate native UI Automation client called `ElementFromHandle` on the Production switch in each locale. It reported the CheckBox control type (50002) and the exact names “Return to main when the workspace closes” and “默认记忆位置”. In both profiles the Toggle pattern changed from On to Off. Both states exposed the full localized explanation through the LegacyIAccessible pattern's CurrentDescription. UIA HelpText was empty.

The locked-writer desktop fixture sends one external copy before a close and one after, then inspects their saved text and rope destinations. It checks a rejected reset, the next wake, the clipboard owner and sequence, and single-rope and overview access to ReBin. Use the following focused run on a Windows test machine.

```powershell
pwsh -File tools/build.ps1 -Action Test -TestRegex 'ROPES[.]default_memory_location|I18N-04[.]desktop|FOLLOW-01[.]collector_head|AR2-15[.]profile_compatibility'
```

### UI checklist

| Check | Result |
| --- | --- |
| Component and layout | Passed. Uses the existing trailing Settings switch, native check box, detail text and row divider. |
| Control states | Checked, unchecked and rejected states reviewed in both languages. Open for actual hover, held press and keyboard focus ring. |
| Edge states | The full description and save error fit the narrow window. Expansion and empty-list presentation do not apply to a binary switch. Open for a delayed write to this row. |
| Input | Native button activation and Space retry passed. Open for a physical pointer and Tab/Shift+Tab navigation. The control accepts no text entry. |
| Accessibility | The Production UIA client verified both localized names, descriptions and On/Off states. Open for a screen reader to announce the name, state and inline failure. |
| Localization and design DPI | Passed the 24-condition narrow-window visual and geometry review. |
| Write failure and rollback | An injected preference error preserved the displayed and saved value. A rejected collector reset kept the workspace visible and permitted a retry. |
| Resources | Recorded GDI/USER counts across three settings openings and 40 language changes. Open for sustained reopen behavior and Settings-specific Direct2D target creation counts. |
| Before/after visual review | The two baseline rows and the added row are visible in both languages. The state captures show the actual error and both thumb positions. |
| Performance | Measured first and repeat openings for all 24 conditions. |
| Physical checks | Open. On an unlocked mixed-DPI machine, move the Settings window between monitors with Windows high contrast enabled. Tab to the switch, press Space and confirm the localized announcement in a screen reader. |
| Automation | Source scanner and scoped source-hash evidence validated. Desktop routing and localized settings tests passed. |

To finish pending-state review, hold an earlier history admission in a disposable test profile, toggle this setting, review the saving feedback and then release the admission. For the resource check, repeat the tray open/close sequence with GDI/USER and Settings Direct2D creation counters and inspect the settled trend. The [source-bound record](../tests/compatibility/fluent/evidence/rope-close.json) lists each open check.
