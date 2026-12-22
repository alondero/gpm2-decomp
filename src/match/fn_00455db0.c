// MATCH: exact
// Oracle function at virtual address 0x00455db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7378;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00455db0(int param_1)
{
    struct {
        int vv;
        int ff;
        int local_c;
        int yy;
    } s;

    s.local_c = 0;
    if (param_1 != 0) {
        FUN_0049d850(99, 0x66, 0x73, 0x41);
    }
    FUN_004091c0(0, 0x62, 0x6f, 5, 0x2c, DAT_006f7378 + 0x7c10);
    for (; s.local_c < *(short *)(&DAT_006b47aa + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0) - 1;
        s.local_c = s.local_c + 1) {
        s.yy = *(short *)(&DAT_006b479c +
            DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0 + s.local_c * 2) + 100;
        FUN_004091c0(0, s.yy, 0x6f, 5, 0x2c, DAT_006f7378 + 0x7c10);
    }
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x19f6, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    FUN_004039a0(s.ff, 0x12, 0x67, 0);
    LoadStringA(DAT_006f7348, 0x1a08, &DAT_006dace0, 0xff);
    s.vv = (int)&DAT_006dace0;
    FUN_004039a0(s.vv, 0x12, 0x77, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(99, 0x66, 0x73, 0x41);
    }
}
