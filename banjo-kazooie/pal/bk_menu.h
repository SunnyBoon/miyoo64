#ifndef BK_PAL_MENU_H
#define BK_PAL_MENU_H
#include "miyoo_common_text.h"

int bk_start_language(void);
void bk_remember_language(void);
int bk_menu_language(void);

/* The kit orders German before French. NBKP dialogue IDs are EN, FR, DE. */
static inline const char *bk_text(const char *en, const char *de, const char *fr)
{
    switch (bk_menu_language()) {
    case 1: return fr;
    case 2: return de;
    default: return en;
    }
}
#define BK_TR(id) bk_text(MIYOO_##id##_3)
#endif
