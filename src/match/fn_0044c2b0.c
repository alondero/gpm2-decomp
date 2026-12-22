// MATCH: exact
// Oracle function at virtual address 0x0044c2b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0055d5c4;
extern int DAT_0057b2e6;
extern int DAT_0069c994;
extern unsigned char DAT_0069cba4;
extern char DAT_0069eb3b;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_006f734c;
extern int DAT_00715088;
extern int DAT_0071508c;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00449fb0(unsigned char param_1);
int FUN_0044c430(void);
int FUN_0044c500(void);
int FUN_00450010(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);

void FUN_0044c2b0(void)
{
    int ff;
    int ss;
    int local_8;

    local_8 = 0;
    DAT_0069cba4 = 0xff;
    DAT_0069c994 = DAT_0057b2e6;
    DAT_0069eb3b = 0;
    LoadStringA(DAT_006f7348, 0x1ac3, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_00405b30(ff, 0x158, 0x140, 0, FUN_0044c430, FUN_0044c500);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    LoadStringA(DAT_006f7348, 0x3b23, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_00405f00(0, ss, 0x19, 0x10e, 4, 0x6c, 1, 0, 0);
    if (DAT_0057b2e6 != 0) {
        FUN_00450010(DAT_00715088 - 1);
    }
    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00406630(local_8, 0x12, local_8 * 0x11 + 0x1e, DAT_006f734c - 0x24, 0x10);
    }
    FUN_00406770(0);
    FUN_004f7d80(0, DAT_006e932c);
    BringWindowToTop(DAT_006e932c);
    if (DAT_0055d5c4 != (HWND)0x0) {
        BringWindowToTop(DAT_0055d5c4);
    }
}
