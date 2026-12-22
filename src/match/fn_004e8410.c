// MATCH: exact
// Oracle function at virtual address 0x004e8410.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern char s_td_resul_pcx_0071afe8[];
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00411d80(char *param_1, unsigned int param_2);

void FUN_004e8410(void)
{
    int iVar1;

    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1b91, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00403d00(iVar1, 0x140, 0x46, 0);
    FUN_00411d80(s_td_resul_pcx_0071afe8, 0x14);
}
