# Paper Mario PAL offline guide

The PAL Miyoo menu opens the app-local guide when `guide/content/guide.tsv`
is usable. Interface and content language follow the effective menu language.
The progress adapter has rules for all 256 entries; natural reward sequences
still need device validation. Progress and settings are kept separately in `guide/progress/`
and `guide/settings/`.

The PAL build compiles `tools/guide-converter/converter.c` from source. From the
guide filter menu, **Generate images** locates the player's supported PAL ROM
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
