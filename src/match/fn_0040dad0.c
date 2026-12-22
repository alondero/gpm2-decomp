// MATCH: exact
// Oracle function at virtual address 0x0040dad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006b4756;
extern unsigned char DAT_006b9560;
extern int DAT_006be738;
extern unsigned char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006f7348;
extern unsigned char DAT_00715958;
extern char s_tickcros_edy_00715948[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406770(unsigned char param_1);
int FUN_0040dbd0(void);
int FUN_0040dda0(void);
int FUN_005232f0(void);
int FUN_00527040(void);

void FUN_0040dad0(void)
{
    unsigned int iVar1;

    int local_8;

    local_8 = 0;
    FUN_005232f0();
    FUN_00527040();
    DAT_006dc704 = DAT_006be738;
    FUN_00403340(s_tickcros_edy_00715948, &DAT_006b9560, 0xdc0);
    LoadStringA(DAT_006f7348, 0x12a2, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x1c0, 0x140, 0, FUN_0040dbd0, FUN_0040dda0);
    FUN_00405c90(1);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        FUN_00405f00(0, &DAT_00715958, 0xb4, local_8 * 0x30 + 0x1e, 0x3c, 0x6d, 0,
            (((int)(unsigned int)DAT_006b4756 >> (unsigned char)local_8 & 1U) != 0 ? 3 : 1), 0);
    }
    FUN_00406770(0);
}
