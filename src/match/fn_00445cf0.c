// MATCH: exact
// Oracle function at virtual address 0x00445cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0();
unsigned char * FUN_004087b0();
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044b050(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, unsigned char param_6)
{
    struct frame {
        char *string;
        int x;
        int width;
        int index;
    } f;

    f.x = param_2 * 0x10 + param_5 + 0x7f;
    switch (param_3) {
    case 0:
        f.width = 0xb4;
        break;
    case 1:
        f.width = 0x140;
        break;
    case 2:
        f.width = 0x1cc;
        break;
    }
    DAT_006dd4f8 = param_4;
    FUN_0044b050(f.width + DAT_006e8eec, f.x, 0x6a, 0xf, 0x13, 0x12);
    FUN_0044b000(f.width + DAT_006e8eec, f.x, 0x6a, 0xf, 0x700);
    f.index = FUN_004417d0(param_1, param_3) - 1;
    if (f.index == -1) {
        LoadStringA(DAT_006f7348, 0x125c, &DAT_006dace0, 0xff);
        f.string = &DAT_006dace0;
        FUN_004039a0(f.string, f.width + DAT_006e8eec, f.x, 0);
    }
    else {
        FUN_004039a0(FUN_004087b0(f.index), f.width + DAT_006e8eec, f.x, 0);
    }
    if (param_6 != 0) {
        FUN_0044d6a0(f.width + DAT_006e8eec, f.x, 0x7e, 0x10);
    }
}
