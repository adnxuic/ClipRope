# Verified development tasks

| Task | Verification |
| --- | --- |
| Choose the collecting rope when the workspace closes | [Capture ordering, settings and visual review](rope-close.md) |
| Move a Floating text card while editing | [Header drag, draft preservation and visual review](editor-move.md) |
| Fill resized text cards with saved content | [Live resize, editing and visual review](resize-paper.md) |
| Hanging double-click in UI Automation editors | [Regression, release gate and visual review](paste-uia.md) |
| Resolve the UI comparison base after a release tag moves | Windows tag run [#4](https://github.com/adnxuic/ClipRope/actions/runs/43451087891) received the previous annotated tag object. A clean checkout must fetch that exact object, peel it to its original commit, and run the UI evidence check before the mandatory regressions. |
| Validate UI evidence across several commits in one push | The scanner requires a matching reviewed record for each changed UI file. Scanner tests exercise overlapping records and rejection of missing, stale or unreviewed evidence. The evidence gate passed against the previous `main` tip and the initial commit used for new tags. |
