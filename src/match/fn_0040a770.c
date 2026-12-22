// MATCH: exact
// Oracle function at virtual address 0x0040a770.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char s_1_02b_00715414[];
extern char s__s__s__s_0071541c[];
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int sprintf();

void FUN_0040a770(void)
{
    int iVar1;
    int ff;
    int ss;

    char local_194 [400];

    LoadStringA(DAT_006f7348, 0x251c, &DAT_006e8a00, 0xff);
    iVar1 = (int)&DAT_006e8a00;
    LoadStringA(DAT_006f7348, 0x1298, &DAT_006dace0, 0xff);
    ff = (int)&DAT_006dace0;
    sprintf(local_194, s__s__s__s_0071541c, ff, s_1_02b_00715414, iVar1);
    LoadStringA(DAT_006f7348, 0x1299, &DAT_006e8a00, 0xff);
    ss = (int)&DAT_006e8a00;
    FUN_0044d760(DAT_006e932c, local_194, ss, 0x30);
}
