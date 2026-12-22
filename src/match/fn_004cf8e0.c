// MATCH: exact
// Oracle function at virtual address 0x004cf8e0.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern char DAT_004cfb80[];
extern char DAT_004cfe70[];
extern unsigned char DAT_005ca094;
extern char DAT_005ca180[];
extern char DAT_005ca188[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00406770();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004417d0();
extern int FUN_004c3df0();
extern int FUN_004cf3d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004cf8e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (*(unsigned char *)(DAT_005ca180 + DAT_005ca094 * 0x2c)) {
    case 0xd:
        if (designers[FUN_00441650(DAT_006dc7e0)].contract_left == 1 && teams[DAT_006dc7e0].contracts[0].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xe:
        if (engineers[FUN_004416b0(DAT_006dc7e0)].contract_left == 1 && teams[DAT_006dc7e0].contracts[1].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xf:
        if (mechanics[FUN_00441710(DAT_006dc7e0)].contract_left == 1 && teams[DAT_006dc7e0].contracts[2].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x10:
        if (commercial_managers[FUN_00441770(DAT_006dc7e0)].contract_left == 1 && teams[DAT_006dc7e0].contracts[3].person != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x11:
        _f.local_4 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
        if (drivers[FUN_004417d0(DAT_006dc7e0, _f.local_4) - 1].contract_races_left == 0) {
            LoadStringA(DAT_006f7348, 0x1b6c, (int)DAT_006dace0, 0xff);
            _f.local_8 = (int)DAT_006dace0;
            FUN_00405b30(_f.local_8, 0x1e0, 0x100, 0, (int)DAT_004cfb80, (int)DAT_004cfe70);
            FUN_00405c90(0x10);
            FUN_00406770(0);
        }
        else {
            FUN_004c3df0();
        }
        return;
    }
}
