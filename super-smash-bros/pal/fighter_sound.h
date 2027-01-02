#ifndef SSB_PAL_FIGHTER_SOUND_H
#define SSB_PAL_FIGHTER_SOUND_H

/* NALP motion scripts and attributes contain cartridge sound numbers.
 * Normalize the fighter banks to the decomp enum before the usual checks
 * and language selection in voices.h. 905 and 695 are the end markers. */
static inline unsigned pal_fighter_sound(unsigned id)
{
    if (id < 309) return id;
    if (id >= 354 && id < 489) return id - 30;
    if (id >= 675 && id < 691) return id - 139;
    if (id >= 691 && id < 754) return 552 + (id - 691) / 3;
    if (id >= 754 && id < 784) return id - 181;
    if (id >= 820 && id < 855) return id - 205;
    if (id >= 856 && id < 901) return id - 206;
    return 695;
}

#endif
