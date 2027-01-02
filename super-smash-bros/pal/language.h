/* Included by the Miyoo menu in the PAL build only. */
#include "../../kit-i18n/miyoo_common_text.h"
#include "../../kit-i18n/miyoo_utf8.h"
#include "../../kit-i18n/miyoo_glyph.inc"

int ssb_pal_language SAVESTATE_EXCLUDE;
static const char *pal_text(const char *text)
{
    static const char *const labels[][3] = {
        {MIYOO_RESUME_3}, {MIYOO_SAVE_3}, {MIYOO_LOAD_3}, {MIYOO_EXIT_3},
        {MIYOO_CONTROLS_3}, {MIYOO_USED_3}, {MIYOO_FREE_3}, {MIYOO_SAVE_FAILED_3},
        {MIYOO_LOAD_FAILED_3}, {MIYOO_RESUME_GAME_3}, {MIYOO_NEW_GAME_3},
        {MIYOO_LANGUAGE_3}, {MIYOO_RESET_DEFAULT_3}, {MIYOO_SAVING_3},
        {"ARE YOU SURE? (A)", "SICHER? (A)", "CONFIRMER ? (A)"},
        {"A: SELECT   B/MENU: BACK", "A: AUSWAHL   B/MENU: ZURÜCK", "A: CHOISIR   B/MENU: RETOUR"},
        {"<  AUTO SAVE  >", "< AUTOSAVE >", "< SAUVEGARDE AUTO >"}
    };
    for (unsigned i = 0; i < sizeof(labels)/sizeof(*labels); i++)
        if (!strcmp(text, labels[i][0])) return labels[i][ssb_pal_language];
    return text;
}
