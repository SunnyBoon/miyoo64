/* NALP draws an English control and a subtitle for the active selection.
 * All sprite and texture storage belongs to the current scene. */
extern int ssb_pal_language;

static void pal_caption(GObj *gobj, void *common, void *menu, unsigned file, unsigned option)
{
    static const struct { unsigned file, option, fr, de; } captions[] = {
        {1, 0, 0x8c38, 0x9378},
        {1, 1, 0x9ab8, 0xa1f8},
        {1, 2, 0xa938, 0xb078},
        {1, 3, 0xb7b8, 0xbef8},
        {2, 0, 0x6ac8, 0x7208},
        {2, 1, 0x7948, 0x8088},
        {2, 2, 0x87c8, 0x8f08},
        {2, 3, 0x9648, 0x9d88},
        {4, 0, 0xc098, 0xc7d8},
        {4, 1, 0xcf18, 0xd658},
        {4, 2, 0xdd98, 0xe4d8},
        {4, 3, 0xec18, 0xf358},
        {4, 4, 0xfa98, 0x101d8},
        {5, 0, 0x51b8, 0x58f8},
        {5, 1, 0x6038, 0x6778},
        {5, 2, 0x6eb8, 0x75f8},
        {6, 0, 0x6858, 0x6f98},
        {6, 1, 0x76d8, 0x7e18},
        {6, 2, 0x8558, 0x8c98},
        {6, 3, 0x93d8, 0x9b18},
        {6, 4, 0xa258, 0xa998},
        {6, 5, 0xb0d8, 0xb818},
        {6, 6, 0xbf58, 0xc698},
        {6, 7, 0xcdd8, 0xd518},
        {7, 0, 0x66a8, 0x6de8},
        {7, 1, 0x7528, 0x7c68},
        {7, 2, 0x83a8, 0x8ae8},
        {7, 3, 0x9228, 0x9968},
        {7, 4, 0xa0a8, 0xa7e8},
    };
    if (!ssb_pal_language) return;
    for (unsigned i = 0; i < sizeof(captions)/sizeof(*captions); i++) {
        if (captions[i].file != file || captions[i].option != option) continue;
        unsigned offset = ssb_pal_language == 1 ? captions[i].de : captions[i].fr;
        SObj *box = lbCommonMakeSObjForGObj(gobj, lbRelocGetFileData(Sprite*, common, 0x2b10));
        SObj *label = lbCommonMakeSObjForGObj(gobj, lbRelocGetFileData(Sprite*, menu, offset));
        box->pos.x = 72.0F;
        box->pos.y = 191.0F;
        label->pos.x = 74.0F;
        label->pos.y = 193.0F;
        box->sprite.attr = (box->sprite.attr & ~SP_FASTCOPY) | SP_TRANSPARENT;
        label->sprite.attr = (label->sprite.attr & ~SP_FASTCOPY) | SP_TRANSPARENT;
        label->sprite.red = label->sprite.green = label->sprite.blue = 255;
        label->envcolor.r = label->envcolor.g = label->envcolor.b = 0;
        return;
    }
}
