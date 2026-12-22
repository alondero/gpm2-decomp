// MATCH: exact
// Oracle function at virtual address 0x004ee7d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b03e4;

unsigned int FUN_004ee7d0(LPVOID param_1, int param_2)
{
    long the_result;
    int the_length;

    the_length = param_2;
    the_result = _hread(DAT_005b03e4, param_1, the_length);
    if ((&the_result)[0] != the_length) {
        return 0xfffffffa;
    }
    else {
        return 0;
    }
}
