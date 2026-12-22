// MATCH: exact
// Oracle function at virtual address 0x00458be0.

#include "chassis.h"

extern unsigned char DAT_00680420;
extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00458be0(int param_1)
{
    FUN_0049d850(0xf, 0x65, 200, 0xc);
    FUN_004091c0(0, (int)chassis[DAT_0069c994][DAT_0069c998].centre_of_gravity, 0x65,
        0x14, 0xc, &DAT_00680420);
    if (param_1 != 0) {
        FUN_0044d6a0(0xf, 0x65, 200, 0xd);
    }
}
