// MATCH: exact
// Oracle function at virtual address 0x004534a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0068040c;
extern int DAT_006be744;
extern unsigned char DAT_006dace0;
extern int DAT_006e8b04;
extern int DAT_006e8eec;
extern int DAT_006f7348;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_00405c90(unsigned char param_1);
int FUN_00406770(unsigned char param_1);
int FUN_00453530(void);
int FUN_00453760(void);

void FUN_004534a0(void)
{
    int local_8[2];

    local_8[1] = 0;
    DAT_0068040c = DAT_006e8b04;
    LoadStringA(DAT_006f7348, 0x242c, &DAT_006dace0, 0xff);
    local_8[0] = (int)&DAT_006dace0;
    FUN_00405b30(local_8[0], 0x140, 0xdc, 0, FUN_00453530, FUN_00453760);
    DAT_006e8eec = 0x10e;
    DAT_006be744 = 0xd8;
    FUN_00405c90(0x10);
    FUN_00406770(0);
}
