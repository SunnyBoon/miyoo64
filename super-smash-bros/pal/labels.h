/* Replace already-relocated Sprite descriptors only. Texture and bitmap
 * pointers continue to refer to the current file in the game's own arena. */
extern int ssb_pal_language;
static void pal_labels(unsigned id, void *data, size_t size)
{
    static const struct { unsigned file, en, de, fr; } labels[] = {
        {1, 0x5570, 0x9378, 0x8c38},
        {1, 0x57e0, 0xa1f8, 0x9ab8},
        {1, 0x84f8, 0xb078, 0xa938},
        {1, 0x5980, 0xbef8, 0xb7b8},
        {2, 0x2a28, 0x7208, 0x6ac8},
        {2, 0x5ac8, 0x8088, 0x7948},
        {2, 0x5f28, 0x8f08, 0x87c8},
        {2, 0x6388, 0x9d88, 0x9648},
        {4, 0x71f8, 0xc7d8, 0xc098},
        {4, 0x73a8, 0xd658, 0xcf18},
        {4, 0x7628, 0xe4d8, 0xdd98},
        {4, 0x7aa8, 0xf358, 0xec18},
        {4, 0x8138, 0x101d8, 0xfa98},
        {4, 0x8780, 0x10f68, 0x10820},
        {5, 0x14e0, 0x58f8, 0x51b8},
        {5, 0x1900, 0x6778, 0x6038},
        {5, 0x1d20, 0x75f8, 0x6eb8},
        {6, 0x24c8, 0x6f98, 0x6858},
        {6, 0x2ec8, 0xb818, 0xb0d8},
        {6, 0x3248, 0xc698, 0xbf58},
        {6, 0x3828, 0xd518, 0xcdd8},
        {7, 0x3690, 0x6de8, 0x66a8},
        {7, 0x3968, 0x7c68, 0x7528},
        {7, 0x3cf8, 0x8ae8, 0x83a8},
        {7, 0x3fc8, 0x9968, 0x9228},
        {7, 0x4228, 0xa7e8, 0xa0a8},

    };
    if (!ssb_pal_language) return;
    for (unsigned i = 0; i < sizeof(labels)/sizeof(*labels); i++) {
        if (labels[i].file != id) continue;
        unsigned src = ssb_pal_language == 1 ? labels[i].de : labels[i].fr;
        if (src + 68 <= size && labels[i].en + 68 <= size)
            memcpy((char *)data + labels[i].en, (char *)data + src, 68);
    }
}
