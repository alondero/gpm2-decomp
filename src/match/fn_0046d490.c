// MATCH: exact
// Oracle function at virtual address 0x0046d490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b4809;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044ff50(int param_1);

void FUN_0046d490(int param_1, int param_2)
{
    struct {
        char *text;
        int loop;
        int row;
        int base;
        int start;
        int limit;
    } frame;

    frame.start = 0;
    frame.limit = 3;
    frame.row = FUN_0044ff50(0x46);
    frame.base = frame.row;
    if (param_1 != -1) {
        frame.limit = param_1;
        frame.start = frame.limit;
    }
    frame.row = frame.row + frame.start;
    frame.base = frame.base + frame.start;
    DAT_006dd4f8 = 0xb;
    for (frame.loop = frame.start; frame.limit >= (frame.loop + 0); frame.loop = frame.loop + 1) {
        FUN_0044af20(*(int *)(&DAT_00692f74 + frame.row * 0x40) + 0x14,
            *(unsigned int *)(&DAT_00692f78 + frame.row * 0x40), 0x4a, 0x13, 0);
        LoadStringA(DAT_006f7348,
            (unsigned char)(&DAT_006b4809)[((&frame.loop)[0] + DAT_0069c994 * 0x1b0) + DAT_0069c998 * 0x90] +
            0x3ab7, &DAT_006dace0, 0xff);
        frame.text = &DAT_006dace0;
        FUN_004039a0(frame.text, *(int *)(&DAT_00692f74 + frame.row * 0x40) + 0x18,
            *(int *)(&DAT_00692f78 + frame.row * 0x40) + 3, 0);
        frame.row = frame.row + 1;
    }
    if (param_2 != 0) {
        if (param_1 == -1) {
            FUN_0044d6a0(*(int *)(&DAT_00692f74 + frame.base * 0x40) + 0x14,
                *(unsigned int *)(&DAT_00692f78 + frame.base * 0x40), 200, 0x3c);
        }
        else {
            FUN_0044d6a0(*(int *)(&DAT_00692f74 + frame.base * 0x40) + 0x14,
                *(unsigned int *)(&DAT_00692f78 + frame.base * 0x40), 100, 0x14);
        }
    }
}
