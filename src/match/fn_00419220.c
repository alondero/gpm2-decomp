// MATCH: exact
// Oracle function at virtual address 0x00419220.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern unsigned char DAT_00715d68;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405f00(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int FUN_00406630(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_004192f0(void);
int FUN_004193c0(void);

void FUN_00419220(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    FUN_00405b30(&DAT_00715d68, 0xb1, 100, 0, FUN_004192f0, FUN_004193c0);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006be744 = 0x61;
    DAT_006e8eec = DAT_006be744;
    LoadStringA(DAT_006f7348, 0x12f1, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405f00(0, iVar1, 0x5a, 0x41, 2, 99, 1, 0, 0);
    for (; local_8 < 3; local_8 = local_8 + 1) {
        FUN_00406630(local_8, 8, local_8 * 0x10 + 5, 0x8c, 0x10);
    }
    FUN_00406770(0);
}
