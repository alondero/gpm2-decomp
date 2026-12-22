// MATCH: exact
// Oracle function at virtual address 0x004088f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_00690a04;
extern unsigned char DAT_00692f9c;
int FUN_00451200(int param_1);

void FUN_004088f0(unsigned int param_1, unsigned int param_2)
{
    int local_c;
    unsigned int local_8;

    local_c = 0;
    local_8 = 0x70;
    if (DAT_00690a04 != 0) {
    scan:
        local_c = local_c + 1;
        if (*(int *)(&DAT_00692f9c + local_c * 0x40) < 100) goto scan;
        while (local_8 < param_2) {
            local_c = local_c + 1;
            local_8 = local_8 + 1;
        }
        if ((param_2 == local_8) && (200 < *(int *)(&DAT_00692f9c + local_c * 0x40))) {
            FUN_00451200(*(int *)(&DAT_00692f9c + local_c * 0x40) - 200);
        }
    }
}
