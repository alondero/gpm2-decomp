// MATCH: exact
// Oracle function at virtual address 0x004486c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned int DAT_006be744;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411340(int param_1);

void FUN_004486c0(void)
{
    int iVar1;

    FUN_00411340(0);
    FUN_0040d810(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14, 0x140,
        DAT_006be744 + 0x23, 0xb, 0, 4);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x127e, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00403d00(iVar1, 0x140, DAT_006be744 + 0x41, 0);
}
