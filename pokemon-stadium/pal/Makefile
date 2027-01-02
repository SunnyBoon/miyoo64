# Pokemon Stadium Universal PAL -> Miyoo Mini, by static recompilation of the player's ROM.
#
#   make -f Makefile.handheld GEN=<gen dir> PLAT=miyoo -j4    # Miyoo Mini (ARM, SDL 1.2)
#   make -f Makefile.handheld GEN=<gen dir> PLAT=pc -j4       # 32-bit x86 proxy (headless): fast tests
#
# GEN: what tools/pksrecomp/run_recomp.sh made from the ROM (funcs/*.c from N64Recomp, pks_functable.c, pks_hle.h,
# pks_layout.h). ROM-derived: it stays in the build tree. This directory is the runtime (Makefile.common says what is
# in it) with the game's own layer: hh_game.h (its id, its env prefix, its defaults) and its hooks (hh_pks.c).

HH_RELEASE ?= 0.1-pal
GAME_HH    := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
GAME_NAME  := Pokemon Stadium PAL
GAME_ELF   := pokestadium
GAME_TAG   := pks
GAME_DEFS  := -DF3DEX_GBI_2=1 -DHH_RESAMPLE_FROM_UCODE=1 -DPORT=1 -DMM64=1 -DPKS=1
GAME_AUDIO_C = $(HH)/audio/hh_aspnaudio.c $(HH)/audio/hh_mixer.c
GAME_SKIP  =
GAME_ASFLAGS =
GAME_REC_INC = -DMM64=1 -DPKS=1 -I $(GAME_HH) -I $(HH)
EXTRA_CFLAGS += -DPKS_REGION=$(REGION)
include $(RUNTIME)/Makefile.common

selector: $(GAME_HH)/app/select.c $(GAME_HH)/profiles.h $(GAME_HH)/hh_glyph.c
	$(CC) $(MARCH) -std=gnu11 -O2 -Wall -D_FILE_OFFSET_BITS=64 $(SDL_CFLAGS) -I$(HH)/kit/platform -o $@ $< $(GAME_HH)/hh_glyph.c $(SDL_LIBS)
