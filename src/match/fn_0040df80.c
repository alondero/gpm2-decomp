// MATCH: exact
// Oracle function at virtual address 0x0040df80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_004112e0(void);

void FUN_0040df80(void)
{
    struct {
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;
    int local_8;

    for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
        LoadStringA(DAT_006f7348, local_8 + 0x21f5, &DAT_006dace0, 0xff);
        s.slot0 = &DAT_006dace0;
        FUN_00406de0(s.slot0, 0x14, local_8 * 0x30 + 0x28, 0, 0xdc);
    }
    if (FUN_004112e0() != 0) {
        DAT_006dd4f8 = -0x24;
    }
    else {
        DAT_006dd4f8 = -0x24;
    }
    LoadStringA(DAT_006f7348, 0x12ad, &DAT_006dace0, 0xff);
    s.slot1 = &DAT_006dace0;
    FUN_00406de0(s.slot1, 0xf7, 0x28, 0, (int)DAT_006dd4f8);
    LoadStringA(DAT_006f7348, 0x12ae, &DAT_006dace0, 0xff);
    s.slot2 = &DAT_006dace0;
    FUN_00406de0(s.slot2, 0xf7, 0x38, 0, (int)DAT_006dd4f8);
    LoadStringA(DAT_006f7348, 0x12af, &DAT_006dace0, 0xff);
    s.slot3 = &DAT_006dace0;
    FUN_00406de0(s.slot3, 0xf7, 0x48, 0, (int)DAT_006dd4f8);
}
