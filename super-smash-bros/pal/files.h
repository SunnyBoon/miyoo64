/* Keep the decomp's logical IDs, including its type-specific byte swaps.
 * PAL adds groups of translated files. The raw reader and leak scanner
 * continue to see the physical cartridge order. */
extern int ssb_pal_language;
static inline unsigned pal_translation(void)
{
    /* Language menu order EN/DE/FR, cartridge order EN/FR/DE. */
    return ssb_pal_language == 1 ? 2 : ssb_pal_language == 2 ? 1 : 0;
}

static inline unsigned pal_file(unsigned id)
{
    if (id == 2132) return 209 + pal_translation(); /* tutorial text */
    if (id == 252) return 265 + pal_translation(); /* tutorial phase links */
    if (id == 254) return 269 + pal_translation(); /* training labels */
    if (id >= 2132) return ROMDATA_RELOC_COUNT;
    return id + 2*(id >= 17) + (id >= 31) + 3*(id >= 170)
              + 4*(id >= 182) + 3*(id >= 199) + 2*(id >= 253) + 2*(id >= 255);
}

static inline unsigned logical_file(unsigned id)
{
    if (id >= 209 && id <= 211) return 2132;
    return id - 2*(id >= 19) - (id >= 34) - 3*(id >= 176)
              - 4*(id >= 192) - 3*(id >= 212) - 2*(id >= 268) - 2*(id >= 272);
}

#define romdata_reloc_info(id,info) romdata_reloc_info(pal_file(id),info)
#define romdata_reloc_read(id,dst,size) romdata_reloc_read(pal_file(id),dst,size)
#define romdata_extern_id(info,i) logical_file(romdata_extern_id(info,i))
