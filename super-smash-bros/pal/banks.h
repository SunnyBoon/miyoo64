#define ROMDATA_SLICE_START   0x00262E20u   /* PAL: relocData table (lLBRelocTableAddr) */
#define ROMDATA_SLICE_END     0x01396C40u   /* PAL: end of fgm.ucd, start of rom_pad */
#define ROMDATA_RELOC_TABLE   0x00262E20u
#define ROMDATA_RELOC_COUNT   2149u
#define ROMDATA_RELOC_ENTRY   12u
#define ROMDATA_MAP_ADDR      0x60000000u   /* fixed mmap address of the slice (save states) */
#define ROMDATA_US_SHA1       "6ee8a41fef66280ce3e3f0984d00b96079442fb9"

/* ROM regions of the audio banks (PAL). */
#define ROMDATA_S1_MUSIC_SBK      0x00C8FEC0u
#define ROMDATA_B1_SOUNDS1_CTL    0x00CB6CD0u
#define ROMDATA_B1_SOUNDS1_TBL    0x00CBD3F0u
#define ROMDATA_B1_SOUNDS2_CTL    0x00DD3D60u
#define ROMDATA_B1_SOUNDS2_TBL    0x00DEAE00u
#define ROMDATA_FGM_UNK           0x0138CA40u
#define ROMDATA_FGM_TBL           0x0138D260u
#define ROMDATA_FGM_UCD           0x01390900u

/* Particle banks: script (.scb) and texture (.txb) ROM ranges (PAL).
 * The decomp names them l<Owner>Particle{Script,Texture}Bank{Lo,Hi}. */
#define ROMDATA_EFCOMMON_SCB      0x00C2FA50u
#define ROMDATA_EFCOMMON_TXB      0x00C324F0u
#define ROMDATA_PARTICLES0_SCB    0x00C7F390u
#define ROMDATA_PARTICLES0_TXB    0x00C7F770u
#define ROMDATA_PARTICLES1_SCB    0x00C7FBB0u
#define ROMDATA_PARTICLES1_TXB    0x00C7FDB0u
#define ROMDATA_PARTICLES2_SCB    0x00C81E10u
#define ROMDATA_PARTICLES2_TXB    0x00C81F60u
#define ROMDATA_ITCOMMON_SCB      0x00C843B0u
#define ROMDATA_ITCOMMON_TXB      0x00C844F0u
#define ROMDATA_GRPUPUPU_SCB      0x00C86D50u
#define ROMDATA_GRPUPUPU_TXB      0x00C86EF0u
#define ROMDATA_GRHYRULE_SCB      0x00C88070u
#define ROMDATA_GRHYRULE_TXB      0x00C88390u
#define ROMDATA_GRYOSTER_SCB      0x00C8B090u
#define ROMDATA_GRYOSTER_TXB      0x00C8B110u
#define ROMDATA_MNTITLE_SCB       0x00C8B340u
#define ROMDATA_MNTITLE_TXB       0x00C8B450u
#define ROMDATA_PARTICLES_END     0x00C8FEC0u
