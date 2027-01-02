#ifndef HMC_PAL_MENU_H
#define HMC_PAL_MENU_H
#include <stdint.h>
#include "../../kit-i18n/miyoo_common_text.h"
#include "../../kit-i18n/miyoo_utf8.h"
void miyoo_glyph_extended(unsigned cp, uint8_t rows[11]);
/* kit-i18n columns are EN DE FR ES IT. The launcher binds this build to one digest. */
#if HMC_REGION == 'D'
#define HMC_COL(en,de,fr,es,it) de
#elif HMC_REGION == 'F'
#define HMC_COL(en,de,fr,es,it) fr
#elif HMC_REGION == 'P'
#define HMC_COL(en,de,fr,es,it) en
#else
#error Unknown HMC region
#endif
#define HMC_EXPAND(...) HMC_COL(__VA_ARGS__)
#define TR(id) HMC_EXPAND(MIYOO_##id##_5)
#define HMC(en,de,fr) HMC_COL(en,de,fr,,)
#define HMC_SLOT HMC("< SLOT %d >", "< PLATZ %d >", "< SLOT %d >")
#define HMC_AUTO HMC("< AUTO SAVE >", "< AUTOSAVE >", "< SAUVEGARDE AUTO >")
#define HMC_WAIT HMC("PLEASE WAIT","BITTE WARTEN","VEUILLEZ PATIENTER")
#define HMC_SWAP HMC("%s %s? A: YES B: NO","%s %s? A: JA B: NEIN","%s %s ? A: OUI B: NON")
#endif
