// MATCH: exact
// Oracle function at virtual address 0x0044a170.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f7c;
extern unsigned char DAT_00692f80;
extern unsigned int DAT_0069743c;
extern int DAT_00697440;
extern unsigned int DAT_00697444;
extern unsigned int DAT_0069c8bc;
extern unsigned char DAT_0069c8cd;
extern unsigned int DAT_0069c8f8;
extern unsigned char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char DAT_0069c948;
extern unsigned char DAT_0069c990;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071508c;
extern unsigned int DAT_00715090;
extern unsigned char DAT_00716fc0;
extern unsigned char DAT_00716fd0;
extern unsigned char DAT_00717440;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
int FUN_00407420(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0044a4c0(void);
int FUN_0044a6e0(void);
int FUN_0044ac50(int param_1, unsigned char param_2);

void FUN_0044a170(int param_1, unsigned char param_2, unsigned int param_3)
{
    char *aa;
    int qq;
    int dd;
    int tt;
    int gg;
    int ww;
    int jj;
    int mm;
    int pp;

    qq = 0;
    gg = *(int *)(&DAT_00692f74 + param_1 * 0x40);
    tt = *(int *)(&DAT_00692f78 + param_1 * 0x40);
    pp = *(int *)(&DAT_00692f7c + param_1 * 0x40);
    DAT_00697444 = param_1;
    FUN_0044ac50(DAT_00697444, 0x42);
    DAT_00697440 = 0x50;
    for (; qq < (int)(unsigned int)(unsigned char)(&DAT_00716fc0)[param_2]; qq = qq + 1) {
        LoadStringA(DAT_006f7348, *(int *)(&DAT_00716fd0 + (unsigned int)param_2 * 4) + qq, &DAT_006dace0,
            0xff);
        aa = &DAT_006dace0;
        jj = FUN_00407d40(aa, 0) + 0x20;
        if ((DAT_00697440 + 0) < jj) {
            DAT_00697440 = jj;
        }
    }
    DAT_0069743c = 0;
    for (qq = 0; qq < (int)(unsigned int)param_2; qq = qq + 1) {
        DAT_0069743c = DAT_0069743c + (unsigned int)(unsigned char)(&DAT_00716fc0)[qq] * 2;
    }
    if (DAT_00697440 + gg > 0x27e) {
        gg = pp - DAT_00697440;
    }
    if (gg < 0) {
        gg = 0;
    }
    ww = (unsigned int)(unsigned char)(&DAT_00716fc0)[param_2] * 0x10;
    if (0x1cb < *(int *)(&DAT_00692f80 + param_1 * 0x40) + ww) {
        tt = *(int *)(&DAT_00692f78 + param_1 * 0x40) - ww;
    }
    else {
        tt = *(int *)(&DAT_00692f80 + param_1 * 0x40);
    }
    if (tt < 0x15) {
        tt = 0x15;
    }
    mm = DAT_00697440;
    DAT_0069c8cd = 0;
    DAT_0069c8f8 = 0;
    DAT_0069c990 = param_2;
    DAT_0069c93e = 0xff;
    dd = *(int *)(&DAT_00716fd0 + (unsigned int)param_2 * 4);
    DAT_0069c948 = 0;
    DAT_0069c8bc = param_3;
    FUN_00405b30(&DAT_00717440, 0, 0, 1, (void *)FUN_0044a4c0, (void *)FUN_0044a6e0);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_0071508c = DAT_0071508c | 4;
    DAT_006e8eec = 0;
    DAT_006be744 = 0;
    DAT_0069c944 = (unsigned short)gg;
    DAT_0069c946 = (unsigned short)tt;
    for (qq = 0; qq < (int)(unsigned int)(unsigned char)(&DAT_00716fc0)[param_2]; qq = qq + 1)
    {
        FUN_00407420(qq, DAT_0069c944, tt, DAT_00697440, 0x10);
        tt = tt + 0x10;
    }
    FUN_00407420(0xffffffff, 0, 0, 0x280, 0x1cc);
    FUN_004066b0(0x15, 0, 0, 1, 1, 0x4026);
    FUN_004066b0(0x16, 0, 0, 1, 1, 0x4028);
    FUN_004066b0(0x17, 0, 0, 1, 1, 0x400d);
    FUN_004066b0(0x17, 0, 0, 1, 1, 0x4020);
    FUN_004066b0(0x18, 0, 0, 1, 1, 0x401b);
    FUN_00406770(0);
    DAT_00715090 = (unsigned int)(unsigned char)(&DAT_00716fc0)[param_2];
}
