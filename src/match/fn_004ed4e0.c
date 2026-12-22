// MATCH: exact
// Oracle function at virtual address 0x004ed4e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef unsigned int UINT_PTR;

extern unsigned short DAT_005b03dc;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern char s_FLI_Play_0071b1dc[];
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004edd10(int param_1);

int FUN_004ed4e0(void)
{
    int iVar1;

    UINT_PTR UVar1;

    UVar1 = SetTimer(DAT_006e932c, 0x1f, (unsigned int)DAT_005b03dc, (TIMERPROC)0x0);
    if (UVar1 == 0) {
        LoadStringA(DAT_006f7348, 0x2301, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, iVar1, s_FLI_Play_0071b1dc, 0);
        FUN_004edd10(1);
        return 0;
    }
    else {
        return 1;
    }
}
