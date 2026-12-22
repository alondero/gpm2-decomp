// MATCH: exact
// Oracle function at virtual address 0x00476ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_00692fdc;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);
int FUN_00477030(void);

void FUN_00476ea0(void)
{
    int iVar1;
    int ii;
    int vv;
    int ff;
    int ss;
    int cc;
    int cccc;

    FUN_0040bd30(0x27);
    FUN_0044ad40(3, DAT_00692fdc + 2, 1);
    DAT_006dd4f8 = 100;
    FUN_00477030();
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x17ed, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    cccc = FUN_004039a0(iVar1, 0x25, 0x41, 4) + 10;
    LoadStringA(DAT_006f7348, 0x1806, &DAT_006dace0, 0xff);
    ii = (int)&DAT_006dace0;
    FUN_004039a0(ii, cccc, 0x41, 6);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1807, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    FUN_004039a0(ff, 0x32, 0x5a, 0);
    LoadStringA(DAT_006f7348, 0x1808, &DAT_006dace0, 0xff);
    vv = (int)&DAT_006dace0;
    FUN_004039a0(vv, 0xa0, 0x5a, 0);
    LoadStringA(DAT_006f7348, 0x1809, &DAT_006dace0, 0xff);
    cc = (int)&DAT_006dace0;
    FUN_004039a0(cc, 0x125, 0x5a, 0);
    LoadStringA(DAT_006f7348, 0x180a, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    FUN_004039a0(ss, 0x32, 0x172, 0);
}
