// MATCH: exact
// Oracle function at virtual address 0x005032e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "chassis.h"
#include "driver.h"
#include "team.h"

#pragma pack(push, 1)
typedef struct { unsigned char b[144]; } _copy_144;
typedef struct { unsigned char b[3704]; } _copy_3704;
#pragma pack(pop)
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069df00;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006b3d31;
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_005032e0(unsigned int param_1, unsigned int param_2)
{
#pragma pack(push, 1)
    struct {
        int uVar1;
        unsigned int local_f10 [926];
        unsigned int local_98 [36];
        unsigned int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = FUN_00441650(param_1);
    _f.uVar1 = FUN_00441650(param_2);
    (&DAT_006b3d31)[_f.local_8 * 0x4c] = (unsigned char)param_2;
    (&DAT_006b3d31)[_f.uVar1 * 0x4c] = (unsigned char)param_1;
    _f.local_8 = FUN_004416b0(param_1);
    _f.uVar1 = FUN_004416b0(param_2);
    (&DAT_006ac4e1)[_f.local_8 * 0x4c] = (unsigned char)param_2;
    (&DAT_006ac4e1)[_f.uVar1 * 0x4c] = (unsigned char)param_1;
    _f.local_8 = FUN_00441710(param_1);
    _f.uVar1 = FUN_00441710(param_2);
    (&DAT_006ad151)[_f.local_8 * 0x4c] = (unsigned char)param_2;
    (&DAT_006ad151)[_f.uVar1 * 0x4c] = (unsigned char)param_1;
    _f.local_8 = FUN_00441770(param_1);
    _f.uVar1 = FUN_00441770(param_2);
    (&DAT_0069d241)[_f.local_8 * 0x4e] = (unsigned char)param_2;
    (&DAT_0069d241)[_f.uVar1 * 0x4e] = (unsigned char)param_1;
    for (_f.local_8 = 0; (int)_f.local_8 < 0x4e; _f.local_8 = _f.local_8 + 1) {
        if (drivers[_f.local_8].team == param_1) {
            drivers[_f.local_8].team = (unsigned char)param_2;
        }
        else if (drivers[_f.local_8].team == param_2) {
            drivers[_f.local_8].team = (unsigned char)param_1;
        }
    }
    for (_f.local_8 = 0; (int)_f.local_8 < 0x10; _f.local_8 = _f.local_8 + 1) {
        if ((int)(char)(&DAT_0069df00)[_f.local_8 * 0x20] == param_1) {
            (&DAT_0069df00)[_f.local_8 * 0x20] = (unsigned char)param_2;
        }
        else if ((int)(char)(&DAT_0069df00)[_f.local_8 * 0x20] == param_2) {
            (&DAT_0069df00)[_f.local_8 * 0x20] = (unsigned char)param_1;
        }
    }
    _f.local_8 = (unsigned int)teams[param_2].field_774;
    _f.uVar1 = teams[param_1].field_774;
    *(_copy_3704 *)(_f.local_f10) = *(_copy_3704 *)((unsigned int *)(&teams[param_1]));
    *(_copy_3704 *)((unsigned int *)(&teams[param_1])) = *(_copy_3704 *)((unsigned int *)(&teams[param_2]));
    *(_copy_3704 *)((unsigned int *)(&teams[param_2])) = *(_copy_3704 *)(_f.local_f10);
    teams[param_2].field_774 = (unsigned char)_f.local_8;
    teams[param_1].field_774 = _f.uVar1;
    for (_f.local_8 = 0; (int)_f.local_8 < 3; _f.local_8 = _f.local_8 + 1) {
        *(_copy_144 *)(_f.local_98) = *(_copy_144 *)((unsigned int *)(chassis[param_1][_f.local_8].part));
        *(_copy_144 *)((unsigned int *)(chassis[param_1][_f.local_8].part)) = *(_copy_144 *)((unsigned int *)(chassis[param_2][_f.local_8].part));
        *(_copy_144 *)((unsigned int *)(chassis[param_2][_f.local_8].part)) = *(_copy_144 *)(_f.local_98);
    }
}
