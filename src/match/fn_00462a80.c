// MATCH: exact
// Oracle function at virtual address 0x00462a80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069eb66;
extern unsigned char DAT_0069eb6c;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned short DAT_00716120;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00462c10(int param_1);
int sprintf();

void FUN_00462a80(void)
{
    int ff;
    int cc;
    int ss;
    char local_6c [100];
    int local_8;

    local_8 = (short)DAT_00716120 + 1;
    FUN_0040bd30(0x43);
    if (*(unsigned short *)(&DAT_0069eb66 + DAT_006dc7e0 * 0xe78) < DAT_00716120) {
        local_8 = local_8 - 1;
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1d7e, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    sprintf(local_6c, ff, local_8);
    FUN_004039a0(local_6c, 0x14, 0x37, 6);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1d7f, &DAT_006dace0, 0xff);
    ss = (int)&DAT_006dace0;
    sprintf(local_6c, ss, local_8);
    FUN_004039a0(local_6c, 0x14, 0x47, 0);
    LoadStringA(DAT_006f7348, 0x1d81, &DAT_006dace0, 0xff);
    cc = (int)&DAT_006dace0;
    sprintf(local_6c, cc, local_8,
        ((int)(unsigned char)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] < 100 ? (int)(unsigned char)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] : 100) > 0 ?
        ((int)(unsigned char)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] < 100 ? (int)(unsigned char)(&DAT_0069eb6c)[DAT_006dc7e0 * 0xe78] : 100) : 0);
    FUN_004039a0(local_6c, 0x14, 0x92, 0);
    FUN_00462c10(0);
}
