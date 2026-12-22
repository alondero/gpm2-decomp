// MATCH: exact
// Oracle function at virtual address 0x005032e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[144]; } _copy_144;
typedef struct { unsigned char b[3704]; } _copy_3704;
#pragma pack(pop)
extern unsigned char DAT_0069d241;
extern unsigned char DAT_0069df00;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006ac4e1;
extern unsigned char DAT_006ad151;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006b3d31;
extern unsigned char DAT_006b4780;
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
        if ((unsigned char)(&DAT_006adb21)[_f.local_8 * 0xae] == param_1) {
            (&DAT_006adb21)[_f.local_8 * 0xae] = (unsigned char)param_2;
        }
        else if ((unsigned char)(&DAT_006adb21)[_f.local_8 * 0xae] == param_2) {
            (&DAT_006adb21)[_f.local_8 * 0xae] = (unsigned char)param_1;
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
    _f.local_8 = (unsigned int)(unsigned char)(&DAT_0069f2a4)[param_2 * 0xe78];
    _f.uVar1 = (&DAT_0069f2a4)[param_1 * 0xe78];
    *(_copy_3704 *)(_f.local_f10) = *(_copy_3704 *)((unsigned int *)(&DAT_0069eb30 + param_1 * 0xe78));
    *(_copy_3704 *)((unsigned int *)(&DAT_0069eb30 + param_1 * 0xe78)) = *(_copy_3704 *)((unsigned int *)(&DAT_0069eb30 + param_2 * 0xe78));
    *(_copy_3704 *)((unsigned int *)(&DAT_0069eb30 + param_2 * 0xe78)) = *(_copy_3704 *)(_f.local_f10);
    (&DAT_0069f2a4)[param_2 * 0xe78] = (unsigned char)_f.local_8;
    (&DAT_0069f2a4)[param_1 * 0xe78] = _f.uVar1;
    for (_f.local_8 = 0; (int)_f.local_8 < 3; _f.local_8 = _f.local_8 + 1) {
        *(_copy_144 *)(_f.local_98) = *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_1 * 0x1b0));
        *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_1 * 0x1b0)) = *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_2 * 0x1b0));
        *(_copy_144 *)((unsigned int *)(&DAT_006b4780 + (_f.local_8 * 0x90 + 0) + param_2 * 0x1b0)) = *(_copy_144 *)(_f.local_98);
    }
}
