# Paper Mario PAL offline guide

The PAL Miyoo menu opens the app-local guide when `guide/content/guide.tsv`
is usable. Interface and content language follow the effective menu language.
The progress adapter has rules for all 256 entries; natural reward sequences
still need device validation. Progress and settings are kept separately in `guide/progress/`
and `guide/settings/`.

The PAL build compiles `tools/guide-converter/converter.c` from source. Pressing **SELECT** in the guide and confirming **Generate images** locates the player's supported PAL ROM
using the port's normal ROM search and creates optional images under
`guide/images/`. The converter verifies the pinned recipe and normalized ROM,
preserves existing valid images, and does not require network access. The
package contains the converter and recipe, never a ROM or generated images.

The guide data and translations were imported from SunnyBoon's
`universal-guide-miyoo64` project. Its provenance statement describes
project-authored text based on researched game information, an HTML reference
and decompilation-based checks; it is not an independent rights review.
Own guide files carry the MIT notice in `guide/LICENSE`; game material and
third-party components are not licensed by that notice. The adapted converter's provenance and licence notice are in
`tools/guide-converter/UPSTREAM.md` and `LICENSE.miyoo64`. Guide content and
converter rights remain subject to provenance review before publication.

## Provenance and review scope

The project owner reports that the original Paper Mario guide text was written
with ChatGPT, translations were created with ChatGPT and Codex, and the project's
own converters were developed with Codex. The owner's MIT notice covers the
project's own contributions; it does not license game content or third-party
material. These accounts describe the creation process, not an independent legal
conclusion. Existing third-party notices remain applicable.

The imported guide, hints, EN/FR/ES overlays and grouping files were compared
byte-for-byte with the UniversalGuide project snapshot used for this integration;
that confirms the import, not the historical authorship of each phrase. The
record mentions an HTML reference and decompilation-based factual checks but
identifies no specific HTML document or URL in the available provenance records.
No external wording comparison is claimed without an identifiable reference.
Technical coordinates, item names and game flags document factual information;
they do not establish authorship or grant permission to reuse prose. Further
identifiable source records, if found, should be reviewed before publication.

Manual checks and selection use a .slotN file per guide and loaded save.
The game’s file menu starts a new or copied save with fresh checks and
archives the destination’s previous files as .old.*. Unassigned global
files remain untouched. Malformed files are moved to .bad.* so a clean
file can be written. This preserves the damaged data for inspection.
Settings remain shared. Savestates use the restored slot’s current manual
checks. Automatic results are read from the restored game.
