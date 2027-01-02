#ifndef HMC_PROFILES_H
#define HMC_PROFILES_H
#include "../hh/miyoo_romfind.h"

struct profile { const char *id, *language, *sha1; };
static const struct profile profiles[] = {
    {"NETP", "English", "139607eba03326fbe9d899663c56e64042d51e84"},
    {"NETF", "Français", "610bf1f4a5cbeb2d6dc3ae1dafc5b3b818f69c26"},
    {"NETD", "Deutsch", "ac5457fff3fcc8d6acffb60fa9a99846d36facf8"}
};
enum { PROFILE_COUNT = sizeof(profiles)/sizeof(profiles[0]) };

static int hmc_probe(const char *file, int *invalid)
{
    uint64_t size;
    int order;
    unsigned char h[64];
    char hash[41];
    if (!mrf_header(file, h, &order, &size)) return -1;
    for (int i = 0; i < PROFILE_COUNT; i++) {
        if (memcmp(h+59, profiles[i].id, 4)) continue;
        if (size == 0x1000000 && h[63] == 0 &&
            mrf_sha1_file(file, order, hash, NULL, NULL) && !strcmp(hash, profiles[i].sha1))
            return i;
        if (invalid) *invalid = i;
        break;
    }
    return -1;
}
#endif
