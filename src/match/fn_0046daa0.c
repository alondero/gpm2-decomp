// MATCH: exact
// Oracle function at virtual address 0x0046daa0.

#include "chassis.h"
#include "team.h"

extern int DAT_0057b2ee;
extern int FUN_00456dc0();
extern int FUN_00506c40();

void FUN_0046daa0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_38;
        int local_34;
        char local_30[44];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (int)_f.local_30;
    _f.local_34 = (int)(chassis[param_1][param_2].part);
    if (DAT_0057b2ee != 0) {
        *(char *)(_f.local_4) = (char)param_1;
        _f.local_4++;
        *(char *)(_f.local_4) = (char)param_2;
        _f.local_4++;
        for (_f.local_38 = 0; _f.local_38 < 0x13; _f.local_38++) {
            *(char *)(_f.local_4) = FUN_00456dc0(param_1, param_2, _f.local_38, 0, 2);
            _f.local_4++;
            *(char *)(_f.local_4) = *(char *)(_f.local_34 + _f.local_38 * 2 + 0x2e);
            _f.local_4++;
        }
        *(int *)(_f.local_4) = teams[param_1].cash;
        FUN_00506c40(0x68, 0, 0xfe, 0, (int)_f.local_30, 0x2c);
    }
}
