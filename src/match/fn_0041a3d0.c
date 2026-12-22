// MATCH: exact
// Oracle function at virtual address 0x0041a3d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069d268;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ac506;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006ad176;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b3d56;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

int FUN_0041a3d0(unsigned int param_1, unsigned int param_2)
{
    int local_10;
    int local_8;
    int local_c;

    switch(param_2) {
    case 4:
        local_8 = FUN_00441650(param_1);
        local_c = *(int *)(&DAT_006b3d34 + local_8 * 0x4c);
        break;
    case 5:
        local_8 = FUN_004416b0(param_1);
        local_c = *(int *)(&(unsigned char)DAT_006ac4e4 + local_8 * 0x4c);
        break;
    case 6:
        local_8 = FUN_00441710(param_1);
        local_c = *(int *)(&DAT_006ad154 + local_8 * 0x4c);
        break;
    case 7:
        local_8 = FUN_00441770(param_1);
        local_c = *(int *)(&DAT_0069d244 + local_8 * 0x4e);
        break;
    }
    for (local_10 = 0; local_10 < 5; local_10 = 1 + local_10) {
        switch(param_2) {
        case 4:
            local_c = local_c + (int)*(short *)(&DAT_006b3d4c + local_10 * 2 + local_8 * 0x4c) *
                *(int *)(&DAT_006b3d56 + local_10 * 4 + local_8 * 0x4c);
            break;
        case 5:
            local_c = local_c + (int)*(short *)(&(unsigned char)DAT_006ac4fc + local_10 * 2 + local_8 * 0x4c) *
                *(int *)(&DAT_006ac506 + local_10 * 4 + local_8 * 0x4c);
            break;
        case 6:
            local_c = local_c + (int)*(short *)(&DAT_006ad16c + local_10 * 2 + local_8 * 0x4c) *
                *(int *)(&DAT_006ad176 + local_10 * 4 + local_8 * 0x4c);
            break;
        case 7:
            local_c = local_c + (int)*(short *)(&DAT_0069d25e + local_10 * 2 + local_8 * 0x4e) *
                *(int *)(&DAT_0069d268 + local_10 * 4 + local_8 * 0x4e);
            break;
        }
    }
    return local_c;
}
