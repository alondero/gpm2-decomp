// MATCH: exact
// Oracle function at virtual address 0x004ee7d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b03e4;

unsigned int FUN_004ee7d0(LPVOID param_1, int param_2)
{
    struct {
        int length;
        long result;
    } local;

    local.length = param_2;
    local.result = _hread(DAT_005b03e4, param_1, local.length);
    if ((&local.result)[0] != local.length) {
        return 0xfffffffa;
    }
    else {
        return 0;
    }
}
