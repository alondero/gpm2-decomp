// MATCH: exact
// Oracle function at virtual address 0x0041f210.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern unsigned char DAT_006dace0;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern short DAT_00716120;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0041ec30(int param_1, int param_2);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int sprintf();

void FUN_0041f210(void)
{
    struct frame {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int loop_index;
        int base_index;
        int dead_39;
        int dead_e6;
        int bound;
        char text [200];
        unsigned int local_8;
    } f;

    f.base_index = 0;
    f.dead_39 = 0x39;
    f.local_8 = 0x99;
    f.dead_e6 = 0xe6;
    FUN_0044ad40(3, 0x12, 1);
    switch(DAT_006e9328) {
    case 4:
        LoadStringA(DAT_006f7348, 0x193e, &DAT_006dace0, 0xff);
        f.slot0 = &DAT_006dace0;
        FUN_00406de0(f.slot0, 0x14, 0x23, 0, 0xdc);
        break;
    case 5:
        LoadStringA(DAT_006f7348, 0x193f, &DAT_006dace0, 0xff);
        f.slot1 = &DAT_006dace0;
        FUN_00406de0(f.slot1, 0x14, 0x23, 0, 0xdc);
        break;
    case 6:
        LoadStringA(DAT_006f7348, 0x1940, &DAT_006dace0, 0xff);
        f.slot2 = &DAT_006dace0;
        FUN_00406de0(f.slot2, 0x14, 0x23, 0, 0xdc);
        break;
    case 7:
        LoadStringA(DAT_006f7348, 0x1941, &DAT_006dace0, 0xff);
        f.slot3 = &DAT_006dace0;
        FUN_00406de0(f.slot3, 0x14, 0x23, 0, 0xdc);
        break;
    }
    LoadStringA(DAT_006f7348, 0x200a, &DAT_006dace0, 0xff);
    f.slot4 = &DAT_006dace0;
    sprintf(f.text, f.slot4, DAT_00716120 + 1);
    FUN_00406de0(f.text, 0x14, 0x14f, 0, 100);
    if (DAT_0069c994 == 0) {
        f.base_index = 0;
        f.bound = 0xf;
    }
    else {
        f.base_index = 0x10;
        f.bound = 0x1f;
    }
    switch(DAT_006e9328) {
    case 4:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 5:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 6:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    case 7:
        for (f.loop_index = f.base_index - 1; (f.loop_index + 0) < f.bound; f.loop_index = f.loop_index + 1) {
            FUN_0041ec30(f.loop_index - f.base_index, 0);
        }
        break;
    }
}
