#include <stdlib.h>
#include "hh_plat.h"
#include "bk_menu.h"
#include "language.h"

extern int func_8031B638(void);           /* language chosen */
extern int code94620_func_8031B5B0(void); /* active dialogue bank */

int bk_start_language(void)
{
    const char *s = getenv("BK_LANGUAGE");
    if (s && s[0] >= '0' && s[0] <= '2' && !s[1]) return s[0] - '0';
    return bk_read_language(hh_plat_save_dir());
}

/* The resume prompt runs before game_init. Once initialized, follow the
 * game's own state, including a different language restored from a slot. */
int bk_menu_language(void)
{
    return func_8031B638() ? code94620_func_8031B5B0() : bk_start_language();
}

/* Only an explicit selection in the game changes the next launch default. */
void bk_remember_language(void)
{
    bk_write_language(hh_plat_save_dir(), code94620_func_8031B5B0());
}
