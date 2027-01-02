#ifndef BK_PAL_REMAP_LOCALE_H
#define BK_PAL_REMAP_LOCALE_H
#include <string.h>
#include "bk_menu.h"

static inline const char *bk_control_text(const char *label)
{
    static const char *const rows[][3] = {
        { MIYOO_CONTROLS_3 }, { MIYOO_RESET_DEFAULT_3 }, { MIYOO_PRESS_3 },
        { MIYOO_PRESS_NEW_3 }, { MIYOO_SWAP_3 }, { MIYOO_TAKE_3 },
        { MIYOO_RESET_ALL_3 }, { MIYOO_RESET_HINT_3 }, { MIYOO_FIXED_3 }, { MIYOO_CHANGE_3 },
        { "A: YES  B: NO", "A: JA  B: NEIN", "A: OUI  B: NON" },
        { "JUMP", "SPRINGEN", "SAUTER" },
        { "ATTACK", "ANGREIFEN", "ATTAQUER" },
        { "CROUCH, Z MOVES", "DUCKEN, Z-AKTIONEN", "ACCROUPI, ACTIONS Z" },
        { "CAMERA BEHIND, TURN", "KAMERA HINTER BANJO", "RECENTRER, TOURNER" },
        { "FIRST PERSON, EGGS", "EGO-PERSPEKTIVE, EIER", "VUE SUBJECTIVE, TIR" },
        { "ZOOM, EGGS BACK", "ZOOM, EIER NACH HINTEN", "ZOOM, TIR ARRIÈRE" },
        { "CAMERA LEFT", "KAMERA LINKS", "CAMÉRA À GAUCHE" },
        { "CAMERA RIGHT", "KAMERA RECHTS", "CAMÉRA À DROITE" },
        { "HOLD: WALK", "HALTEN: GEHEN", "TENIR: MARCHER" },
        { "MOVE", "BEWEGEN", "SE DÉPLACER" },
    };
    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i)
        if (!strcmp(label, rows[i][0])) return bk_text(rows[i][0], rows[i][1], rows[i][2]);
    return label; /* PAUSE and physical button names */
}
#define MIYOO_REMAP_TRANSLATE(s) bk_control_text(s)
#endif
