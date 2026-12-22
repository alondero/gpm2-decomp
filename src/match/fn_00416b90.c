// MATCH: exact
// Oracle function at virtual address 0x00416b90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e8eec;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, char param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00416b90(int param_1, int param_2)
{
    struct {
        unsigned int local_18;
        int local_14;
        int local_10;
        int local_8;
        int xx;
    } s;

    s.xx = 0x41;
    s.local_10 = 0;
    s.local_14 = 0;
    if (param_2 != 0) {
        s.local_8 = 0xdc;
        s.local_18 = 0xdc;
    }
    else {
        s.local_8 = 0xdc;
        s.local_18 = 0xb;
    }
    for (; s.local_10 < param_1 + 0; s.local_10 = s.local_10 + 1) {
        if ((&DAT_0069eb3b)[s.local_10 * 0xe78] != 2) {
            s.xx = s.xx + 0x10;
            s.local_14 = s.local_14 + 1;
        }
    }
    FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[s.local_10 * 0xe78] * 0x14, 0x14, s.xx, 0,
        s.local_8);
    FUN_00445cf0(param_1, s.local_14, 0, s.local_18, 0xffffffe2, 0);
    FUN_00445cf0(param_1, s.local_14, 1, s.local_18, 0xffffffe2, 0);
    FUN_00445cf0(param_1, s.local_14, 2, s.local_18, 0xffffffe2, 0);
    FUN_0044d6a0(DAT_006e8eec + 0x14, DAT_006be744 * 1 + s.xx, 600, 0x10);
}
