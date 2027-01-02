#include "profiles.h"
#include "hh_plat.h"

/* Release gate V pairs the staged filename with this executable's identity. */
const char hmc_cartridge[] = { 'N','E','T', HMC_REGION, 0 };

void hh_card_allow_rebuild(void) {}
void hh_card_rebuild_done(void) {}

const char *hh_card_setup(void)
{
    const char *file = getenv("HMC_ROM");
    int profile = file ? hmc_probe(file, NULL) : -1;
    if (profile < 0 || strcmp(profiles[profile].id, hmc_cartridge)) {
        fprintf(stderr, "PAL ROM missing, damaged or wrong region\n");
        exit(1);
    }
    return file;
}
