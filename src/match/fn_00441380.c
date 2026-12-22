// MATCH: exact
// Oracle function at virtual address 0x00441380.

#include "staff.h"

extern char DAT_00697430[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern int panel_control;
extern int FUN_00406e20();
extern int FUN_00440210();
extern int FUN_00441290();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();

void FUN_00441380(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        switch (DAT_0069c998) {
        case 1:
            _f.local_4 = FUN_00441650(*(int *)DAT_00697430);
            designers[_f.local_4].team = designers[DAT_0069c99c].team;
            designers[DAT_0069c99c].team = *(char *)DAT_00697430;
            break;
        case 2:
            _f.local_4 = FUN_004416b0(*(int *)DAT_00697430);
            engineers[_f.local_4].team = engineers[DAT_0069c99c].team;
            engineers[DAT_0069c99c].team = *(char *)DAT_00697430;
            break;
        case 3:
            _f.local_4 = FUN_00441710(*(int *)DAT_00697430);
            mechanics[_f.local_4].team = mechanics[DAT_0069c99c].team;
            mechanics[DAT_0069c99c].team = *(char *)DAT_00697430;
            break;
        case 4:
            _f.local_4 = FUN_00441770(*(int *)DAT_00697430);
            commercial_managers[_f.local_4].team = commercial_managers[DAT_0069c99c].team;
            commercial_managers[DAT_0069c99c].team = *(char *)DAT_00697430;
            break;
        }
    case 1:
        FUN_00406e20(4);
        FUN_00440210(DAT_0069c998);
        return;
    default:
        _f.local_8 = *(int *)DAT_00697430;
        *(int *)DAT_00697430 = panel_control - 2;
        if (_f.local_8 != *(int *)DAT_00697430) {
            FUN_00441290(*(int *)DAT_00697430, 1);
            FUN_00441290(_f.local_8, 1);
        }
        return;
    }
}
