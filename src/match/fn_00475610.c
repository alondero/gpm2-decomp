// MATCH: exact
// Oracle function at virtual address 0x00475610.

#include "team.h"

extern short player_team;

int FUN_00475610(void)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (unsigned int)(teams[player_team].cash - teams[player_team].loan) >> 2;
    if ((unsigned int)teams[player_team].cash < teams[player_team].loan) {
        _f.local_4 = 0;
    }
    else {
        _f.local_4 = _f.local_4 / 0x3e8 * 0x3e8;
        _f.local_4 -= teams[player_team].loan;
        if (_f.local_4 < 1) {
            _f.local_4 = 0;
        }
    }
    return _f.local_4;
}
