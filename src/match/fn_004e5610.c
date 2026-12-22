// MATCH: exact
// Oracle function at virtual address 0x004e5610.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int FUN_004e5610(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int second;
        int first;
    } f;
#pragma pack(pop)

    f.first = param_1;
    f.second = param_2;
    if (*(short *)((&f.second)[0] + 0x2a) > (*(short *)(f.first + 0x2a))) {
        return 0xffffffff;
    }
    if (*(short *)((&f.second)[0] + 0x2a) < (*(short *)(f.first + 0x2a))) {
        return 1;
    }
    if (*(short *)((&f.second)[0] + 0x2c) < (*(short *)(f.first + 0x2c))) {
        return 0xffffffff;
    }
    if (*(short *)((&f.second)[0] + 0x2c) > (*(short *)(f.first + 0x2c))) {
        return 1;
    }
    if (*(short *)((&f.second)[0] + 0x2e) < (*(short *)(f.first + 0x2e))) {
        return 0xffffffff;
    }
    if (*(short *)((&f.second)[0] + 0x2e) > (*(short *)(f.first + 0x2e))) {
        return 1;
    }
    return 0;
}
