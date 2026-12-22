// MATCH: exact
// Oracle function at virtual address 0x004499a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_006973e0;
extern int DAT_0069c994;
extern int DAT_006be744;
extern char DAT_006dace0;
extern int DAT_006e8eec;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern short _DAT_00716256;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
int FUN_00449a90(void);
int FUN_00449c40(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_004499a0(unsigned int param_1)
{
    int iVar1;

    int local_8;

    DAT_006973e0 = param_1;
    DAT_0069c994 = (int)_DAT_00716256;
    LoadStringA(DAT_006f7348, 0x3b0f, &DAT_006dace0, 0xff);
    iVar1 = (int)&DAT_006dace0;
    FUN_00405b30(iVar1, 0x118, 0x140, 0, FUN_00449a90, FUN_00449c40);
    DAT_0071508c = DAT_0071508c | 0x20;
    DAT_006e8eec = 0x22;
    DAT_006be744 = 0x53;
    FUN_00449fb0(2);
    for (local_8 = 0; local_8 < 5; local_8 = local_8 + 1) {
        FUN_004066b0(local_8, 0, local_8 * 0x20 + 0x1e, 0xc0, 0x1c, local_8 + 0x31);
    }
    FUN_004066b0(10, 0, 0, 1, 1, 0x4009);
    FUN_00406770(0);
}
