// MATCH: exact
// Oracle function at virtual address 0x004cccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern int DAT_006e932c;
extern char s_ERROR_0071993c[];
extern char s_drivers__d_and__d_point_to_the_s_0071990c[];
int sprintf();

void FUN_004cccf0(void)
{
    char local_d4 [200];
    int local_c;
    int local_8;

    for (local_8 = 0; local_8 < 0x4e; local_8 = local_8 + 1) {
        for (local_c = 0; local_c < 0x4e; local_c = local_c + 1) {
            if (((drivers[local_c].team == drivers[local_8].team) &&
                (drivers[local_c].seat == drivers[local_8].seat)) &&
                ((local_c + 0) != local_8)) {
                sprintf(local_d4, s_drivers__d_and__d_point_to_the_s_0071990c, local_c, local_8);
                MessageBoxA(DAT_006e932c, local_d4, s_ERROR_0071993c, 0);
            }
        }
    }
}
