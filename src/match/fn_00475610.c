// MATCH: exact
// Oracle function at virtual address 0x00475610.

#include "team.h"

extern short player_team;

int FUN_00475610(void)
{
#pragma pack(push, 1)
    struct {
        int result;
    } _f;
#pragma pack(pop)

    _f.result = (unsigned int)(teams[player_team].cash - teams[player_team].loan) >> 2;
    if ((unsigned int)teams[player_team].cash < teams[player_team].loan) {
        _f.result = 0;
    }
    else {
        _f.result = _f.result / 0x3e8 * 0x3e8;
        _f.result -= teams[player_team].loan;
        if (_f.result < 1) {
            _f.result = 0;
        }
    }
    return _f.result;
}
