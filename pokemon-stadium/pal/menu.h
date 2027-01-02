#ifndef PKS_PAL_MENU_H
#define PKS_PAL_MENU_H
#include <stdint.h>
#include "../../kit-i18n/miyoo_common_text.h"
#include "../../kit-i18n/miyoo_utf8.h"
void miyoo_glyph(unsigned cp, uint8_t rows[8]);
/* kit-i18n columns are EN DE FR ES IT. The launcher binds this build to one digest. */
#if PKS_REGION == 'D'
#define PKS_COL(en,de,fr,es,it) de
#elif PKS_REGION == 'F'
#define PKS_COL(en,de,fr,es,it) fr
#elif PKS_REGION == 'I'
#define PKS_COL(en,de,fr,es,it) it
#elif PKS_REGION == 'S'
#define PKS_COL(en,de,fr,es,it) es
#else
#error Unknown PKS region
#endif
#define PKS_EXPAND(...) PKS_COL(__VA_ARGS__)
#define TR(id) PKS_EXPAND(MIYOO_##id##_5)
#define PKS_SLOT PKS_COL("", "< PLATZ %d >", "< SLOT %d >", "< RANURA %d >", "< SLOT %d >")
#define PKS_AUTO PKS_COL("", "< AUTOSAVE >", "< SAUVEGARDE AUTO >", "< AUTOGUARDADO >", "< AUTOSALVATAGGIO >")
#define PKS_WAIT PKS_COL("", "BITTE WARTEN","VEUILLEZ PATIENTER","ESPERA","ATTENDI")
#define PKS_SWAP PKS_COL("", "%s %s? A: JA B: NEIN","%s %s ? A: OUI B: NON","%s %s? A: SÍ B: NO","%s %s? A: SÌ B: NO")
#endif
