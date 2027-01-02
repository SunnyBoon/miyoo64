/* Translate engine sound requests at the two public entry points only.
 * References within the cartridge's sound programs are already PAL IDs.
 * NALP lists 110 localized base IDs at ROM 0x52f38 (u16). Each triplet
 * is English, French, German. The decomp enum uses the US ordering. */
extern int ssb_pal_language;
static unsigned pal_sound_id(unsigned id)
{
    const unsigned lang = ssb_pal_language == 1 ? 2 : ssb_pal_language == 2 ? 1 : 0;
    if (id < 309) return id;
    if (id < 324) return 309 + 3 * (id - 309) + lang;
    if (id < 459) return id + 30;
    if (id < 468) return 489 + 3 * (id - 459) + lang;
    if (id == 468 || id == 473 || id == 474) return 905; /* removed denial clips */
    if (id < 473) return 516 + 3 * (id - 469) + lang;
    if (id < 509) return 528 + 3 * (id - 475) + lang;
    if (id == 509) return 905; /* no PAL ready call here */
    if (id < 515) return 630 + 3 * (id - 510) + lang;
    if (id < 526) return 905; /* unused robot echoes and final stage */
    if (id < 536) return 645 + 3 * (id - 526) + lang;
    if (id < 552) return id + 139;
    if (id < 573) return 691 + 3 * (id - 552) + lang;
    if (id < 603) return id + 181;
    if (id < 615) return 784 + 3 * (id - 603) + lang;
    if (id < 650) return id + 205;
    if (id < 695) return id + 206;
    return 905; /* rejected by the existing sound count check */
}
