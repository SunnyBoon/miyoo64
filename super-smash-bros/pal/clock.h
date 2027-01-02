#ifndef SSB_PAL_CLOCK_H
#define SSB_PAL_CLOCK_H

/* NALP rev 0, ROM 0x38cc..0x38f8. The periodic timer delivers message
 * 4 independently of VI message 1. Its units are CPU Count cycles. */
#define PAL_TIMER_MESSAGE 4
#define PAL_TIMER_CYCLES 781218u
#define PAL_FIELD_HZ 50u
#define PAL_COUNT_HZ 46875000u
#define PAL_FIELD_CYCLES (PAL_COUNT_HZ / PAL_FIELD_HZ)

#endif
