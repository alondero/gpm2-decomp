// MATCH: exact
// Oracle function at virtual address 0x0040d500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern char DAT_00715920;
extern char DAT_00715928;
extern char DAT_00715930;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00411d00(void);
int sprintf();

void FUN_0040d500(void)
{
    int iVar1;
    int ff;
    int ss;

    char local_d0 [200];
    int local_8;

    local_8 = (int)DAT_006dd4f8;
    FUN_00411d00();
    DAT_006dd4f8 = 10;
    LoadStringA(DAT_006f7348, 0x2522, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    sprintf(local_d0, &DAT_00715920, iVar1);
    FUN_004039a0(local_d0, 10, 4, 7);
    LoadStringA(DAT_006f7348, 0x2523, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    sprintf(local_d0, &DAT_00715928, ff);
    FUN_004039a0(local_d0, 0x32, 4, 7);
    LoadStringA(DAT_006f7348, 0x2524, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    sprintf(local_d0, &DAT_00715930, ss);
    FUN_004039a0(local_d0, 0x73, 4, 7);
    DAT_006dd4f8 = (unsigned char)local_8;
}
