#ifndef PKS_PROFILES_H
#define PKS_PROFILES_H
#include "../hh/miyoo_romfind.h"

struct profile { const char *id, *language, *sha1; };
static const struct profile profiles[] = {
    {"NPOD", "Deutsch", "6a25903e733f071e7d6ea54529b7fd60b760cda3"},
    {"NPOF", "Français", "4f7267ccaba4a8a9b0ae2cb89e191bc69b153ddc"},
    {"NPOI", "Italiano", "db5f2797c377fa8957b97465fc5738d6999ff240"},
    {"NPOS", "Español", "f39911ad0bedccc3e44d4338507c73bfa97856bf"}
};
enum { PROFILE_COUNT = sizeof(profiles)/sizeof(profiles[0]) };

static int pks_probe(const char *file, int *invalid)
{
    uint64_t size;
    int order;
    unsigned char h[64];
    char hash[41];
    if (!mrf_header(file, h, &order, &size)) return -1;
    for (int i = 0; i < PROFILE_COUNT; i++) {
        if (memcmp(h+59, profiles[i].id, 4)) continue;
        if (size == 0x2000000 && h[63] == 0 &&
            mrf_sha1_file(file, order, hash, NULL, NULL) && !strcmp(hash, profiles[i].sha1))
            return i;
        if (invalid) *invalid = i;
        break;
    }
    return -1;
}
#endif
