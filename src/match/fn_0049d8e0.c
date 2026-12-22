// MATCH: exact
// Oracle function at virtual address 0x0049d8e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_0049d8e0(void)
{
    struct {
        char *slot0;
        char *slot1;
        char *slot2;
        char *slot3;
        char *slot4;
        char *slot5;
        char *slot6;
    } s;

    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348, 0x12c2, &DAT_006dace0, 0xff);
    s.slot6 = &DAT_006dace0;
    FUN_004039a0(s.slot6, 0x1c, 0x22, 0);
    LoadStringA(DAT_006f7348, 0x1bfb, &DAT_006dace0, 0xff);
    s.slot5 = &DAT_006dace0;
    FUN_004039a0(s.slot5, 0x2f, 0x22, 0);
    LoadStringA(DAT_006f7348, 0x115e, &DAT_006dace0, 0xff);
    s.slot4 = &DAT_006dace0;
    FUN_004039a0(s.slot4, 0xa1, 0x22, 0);
    if (DAT_0066dc37 == '') {
        LoadStringA(DAT_006f7348, 0x1bfc, &DAT_006dace0, 0xff);
        s.slot3 = &DAT_006dace0;
        FUN_004039a0(s.slot3, 0xd7, 0x22, 0);
    }
    else if (DAT_0066dc37 == '') {
        LoadStringA(DAT_006f7348, 0x3b3d, &DAT_006dace0, 0xff);
        s.slot2 = &DAT_006dace0;
        FUN_004039a0(s.slot2, 0xd7, 0x22, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x1bfd, &DAT_006dace0, 0xff);
        s.slot1 = &DAT_006dace0;
        FUN_004039a0(s.slot1, 0xd7, 0x22, 0);
    }
    LoadStringA(DAT_006f7348, 0x922, &DAT_006dace0, 0xff);
    s.slot0 = &DAT_006dace0;
    FUN_004039a0(s.slot0, 0x10f, 0x22, 0);
}
