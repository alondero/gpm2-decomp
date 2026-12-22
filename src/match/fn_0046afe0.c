// MATCH: exact
// Oracle function at virtual address 0x0046afe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0068118c;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8ed0;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0046afe0(int param_1)
{
    struct {
        int ff;
        int sVar1;
        int iVar2;
        char text[200];
        int percent;
    } s;

    s.sVar1 = *(short *)(&DAT_006b47ac + DAT_0069c998 * 0x90 + DAT_0069c994 * 0x1b0);
    if (param_1 != 0) {
        FUN_0049d850(0xf, 0x165, 0x226, 0xe);
        FUN_0049d850(0xd1, 0x17e, 0xb3, 0x10);
    }
    s.iVar2 = s.sVar1 * 100 / 128;
    s.percent = 100 - s.iVar2;
    FUN_004091c0(0, DAT_0068118c, 0x168, 0x10, 0xc, DAT_006e8ed0 + 0x9060);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x26b3, &DAT_006dace0, 0xff);
    s.ff = (int)&DAT_006dace0;
    sprintf(s.text, s.ff, s.iVar2, s.percent);
    FUN_004039a0(s.text, 0xd1, 0x17e, 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x16, 0x165, 0x230, 0x28);
    }
}
