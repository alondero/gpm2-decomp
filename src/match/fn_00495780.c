// MATCH: exact
// Oracle function at virtual address 0x00495780.

#include "chassis.h"
#include "team.h"

int FUN_00495780(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = chassis[param_1][param_2].driver_aids;
    _f.local_c = 0;
    _f.local_8 = 0;
    for (; _f.local_c < 9; _f.local_c++) {
        if ((_f.local_4 & 1 << (char)_f.local_c) != 0) {
            switch (_f.local_c) {
            case 0:
            case 8:
                _f.local_8 += teams[param_1].line_progress[_f.local_c] / 0xa;
                break;
            }
        }
    }
    return _f.local_8;
}
