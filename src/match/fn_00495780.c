// MATCH: exact
// Oracle function at virtual address 0x00495780.

#include "chassis.h"
#include "team.h"

int FUN_00495780(int team, int seat)
{
#pragma pack(push, 1)
    struct {
        int i;
        int result;
        int driver_aids;
    } _f;
#pragma pack(pop)

    _f.driver_aids = chassis[team][seat].driver_aids;
    _f.i = 0;
    _f.result = 0;
    for (; _f.i < 9; _f.i++) {
        if ((_f.driver_aids & 1 << (char)_f.i) != 0) {
            switch (_f.i) {
            case 0:
            case 8:
                _f.result += teams[team].line_progress[_f.i] / 0xa;
                break;
            }
        }
    }
    return _f.result;
}
