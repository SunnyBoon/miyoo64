# Paper Mario PAL offline guide: M3.1 foundation

This branch is based on the OoT offline-guide commit `8a112889`. The intended Paper Mario review is a separate, stacked change: once the OoT change is integrated, target the Paper Mario PR at that resulting base rather than introducing a second copy of `kit-guide`.

`content/` preserves the 256-entry Paper Mario standard guide, its four legacy group mappings, hints, EN/FR/ES overlays, manifest and badge-image recipe from the existing UniversalGuide reference. `images/map.tsv` preserves the existing image references; the remaining image assets are generated locally from the player's ROM. The data's legacy TSV header uses guide ID `sample`; the existing manifest uses `standard`. The menu integration must account for that distinction rather than silently discarding existing progress.

The PAL Miyoo build links the shared bitmap-font guide engine and the existing Paper Mario progress adapter. The reference adapter supports 241 of 256 IDs; the other 15 remain manual. This is a development foundation: guide menu access, app-local runtime directory initialization, image generation and regular packaging are not yet integrated or validated here. The intended runtime directories are `guide/content/`, `guide/images/`, `guide/tools/`, `guide/progress/` and `guide/settings/`. The preserved image map requires the Paper Mario image adapter to resolve it from the intended app-local path.

No network catalog, downloads, TLS component or SDL_ttf is added by this foundation. The existing Paper Mario mapping and live-state adapter were retained without adding detection rules or changing their reward-in-progress handling. See the M3.1 evidence report for build inputs and validation limits.
