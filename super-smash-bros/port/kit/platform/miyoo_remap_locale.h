/* Enable the shared controls panel's UTF-8 path only for the PAL menu. */
#ifdef SSB_PAL
#include "miyoo_common_text.h"
extern int ssb_pal_language;
static const char *ssb_remap_text(const char *text)
{
    static const char *const labels[][3] = {
        {MIYOO_CONTROLS_3}, {MIYOO_RESET_DEFAULT_3}, {MIYOO_PRESS_3},
        {MIYOO_PRESS_NEW_3}, {MIYOO_SWAP_3}, {MIYOO_TAKE_3},
        {MIYOO_RESET_ALL_3}, {MIYOO_RESET_HINT_3}, {MIYOO_FIXED_3},
        {MIYOO_CHANGE_3}, {"A: YES  B: NO", "A: JA B: NEIN", "A: OUI B: NON"}
    };
    for (unsigned i = 0; i < sizeof(labels) / sizeof(*labels); ++i)
        if (!strcmp(text, labels[i][0])) return labels[i][ssb_pal_language];
    return text;
}
#define MIYOO_REMAP_TRANSLATE(s) ssb_remap_text(s)
#endif
