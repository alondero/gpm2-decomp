// MATCH: exact
// Oracle function at virtual address 0x00461b80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int DAT_0069c994;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb6d;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Electrical_System_0071d330;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00461de0(int param_1);
int FUN_00461ed0(int param_1);
int FUN_00462050(int param_1, int param_2);

void FUN_00461b80(void)
{
    struct {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int iVar1;
        int local_14;
        int local_10;
        int iVar3;
        int local_8;
    } fr;

    fr.local_8 = DAT_0069c994;
    fr.iVar1 = DAT_0069c998;
    fr.local_14 = 0;
    if (DAT_0069c994 == 0) {
        FUN_0040bd30(0x45);
    }
    else {
        FUN_0040bd30(0x41);
    }
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b0d, &DAT_006dace0, 0xff);
    fr.slot0 = &DAT_006dace0;
    fr.iVar3 = FUN_004039a0(fr.slot0, 0x1e, 0x41, 4);
    LoadStringA(DAT_006f7348, 0x1d66, &DAT_006dace0, 0xff);
    fr.slot1 = &DAT_006dace0;
    FUN_004039a0(fr.slot1, fr.iVar3 + 8, 0x41, 6);
    for (fr.local_10 = 0; fr.local_10 < (&fr.iVar1)[0]; fr.local_10 = fr.local_10 + 1, fr.local_8 = fr.local_8 + 1) {
        if ((((fr.local_8 != 8) && (fr.local_8 != 9)) && (fr.local_8 != 10)) && (fr.local_8 != 0x10)) {
            FUN_00462050(fr.local_14, 0);
            DAT_006dd4f8 = 100;
            FUN_004039a0((&PTR_s_Electrical_System_0071d330)[fr.local_8], 0x32, fr.local_14 * 0x14 + 0x91, 0);
            FUN_004091c0(min(teams[DAT_006dc7e0].part_stage[fr.local_8], 9), 0x1e, fr.local_14 * 0x14 + 0x8f, 0x10, 0x10, DAT_006f7344);
            fr.local_14 = fr.local_14 + 1;
        }
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1d63, &DAT_006dace0, 0xff);
    fr.slot2 = &DAT_006dace0;
    FUN_004039a0(fr.slot2, 0x1e, 0x55, 0);
    LoadStringA(DAT_006f7348, 0x1d64, &DAT_006dace0, 0xff);
    fr.slot3 = &DAT_006dace0;
    FUN_004039a0(fr.slot3, 0x1e, 0x65, 0);
    LoadStringA(DAT_006f7348, 0x1d65, &DAT_006dace0, 0xff);
    fr.slot4 = &DAT_006dace0;
    FUN_004039a0(fr.slot4, 0x1e, 0x75, 0);
    FUN_00461de0(0);
    FUN_00461ed0(0);
}
