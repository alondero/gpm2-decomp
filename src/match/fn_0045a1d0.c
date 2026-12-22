// MATCH: exact
// Oracle function at virtual address 0x0045a1d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short DAT_00645d02;
extern short DAT_0069cefa;
extern char DAT_006b47f4;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char s________00717960[];
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00459eb0(int param_1, int param_2);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0045a1d0(unsigned int param_1, int param_2, int param_3, int param_4, int param_5)
{
    char pp [32];
    char *mm;
    char *jj;
    char *ww;
    char *tt;

    *(unsigned short *)(&DAT_006b47f4 + param_2 * 0x90 + param_1 * 0x1b0) = FUN_00459eb0(param_1, param_2);
    FUN_0049d850(param_3, param_4, 0x8f, 0x2d);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1a4a, &DAT_006dace0, 0xff);
    mm = &DAT_006dace0;
    FUN_004039a0(mm, param_3 + 5, param_4 + 5, 0);
    LoadStringA(DAT_006f7348, 0x1a4b, &DAT_006dace0, 0xff);
    jj = &DAT_006dace0;
    FUN_004039a0(jj, param_3 + 5, param_4 + 0x19, 0);
    DAT_006dd4f8 = 0xb;
    if (DAT_00645d02 == 6) {
        sprintf(pp, s________00717960);
    }
    else {
        LoadStringA(DAT_006f7348, 0x385, &DAT_006dace0, 0xff);
        ww = &DAT_006dace0;
        sprintf(pp, ww, (int)*(short *)(&DAT_006b47f4 + param_2 * 0x90 + param_1 * 0x1b0)
            );
    }
    FUN_004039a0(pp, param_3 + 100, param_4 + 5, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x385, &DAT_006dace0, 0xff);
    tt = &DAT_006dace0;
    sprintf(pp, tt, (int)DAT_0069cefa);
    FUN_004039a0(pp, param_3 + 100, param_4 + 0x19, 0);
    if (param_5 != 0) {
        FUN_0044d6a0(param_3 - 1, param_4 - 1, 0x90, 0x2e);
    }
}
