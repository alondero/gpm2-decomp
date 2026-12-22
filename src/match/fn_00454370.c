// MATCH: exact
// Oracle function at virtual address 0x00454370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"

extern short DAT_00645d02;
extern char DAT_006b4780;
extern int DAT_00680404;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006dace0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007177d0;
extern char DAT_007177d4;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00458b00(int param_1, int param_2);
int sprintf();

void FUN_00454370(unsigned int param_1)
{
    int iVar1;

    int local_34;
    char local_30 [40];
    int local_8;

    local_8 = FUN_004417d0(DAT_0069c994, DAT_0069c998);
    local_34 = 0xb8;
    DAT_00680404 = DAT_0069c998;
    FUN_00458b00(4, 4);
    if (DAT_00645d02 == 5) {
        local_34 = local_34 - 0x20;
    }
    DAT_006dd4f8 = 0xb;
    sprintf(local_30, &DAT_007177d0, (chassis[DAT_0069c994][DAT_0069c998].part) + 0x6a);
    local_34 = FUN_004039a0(local_30, local_34, 0x1b1, 0);
    DAT_006dd4f8 = 100;
    if (local_8 == 0) {
        LoadStringA(DAT_006f7348, 0x19e8, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        sprintf(local_30, iVar1);
    }
    else {
        sprintf(local_30, &DAT_007177d4, FUN_004087b0(local_8 - 1));
    }
    FUN_004039a0(local_30, local_34, 0x1b1, 0);
    FUN_0044eb90(4, param_1 < 1 ? 4 : 0);
    if (param_1 != 0) {
        FUN_0044d6a0(0x2d, 0x1b1, 0x9b, 0x10);
    }
}
