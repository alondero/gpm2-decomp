// MATCH: exact
// Oracle function at virtual address 0x00475610.

#include "team.h"

extern char DAT_0069f4e0[];
extern short DAT_006dc7e0;

int FUN_00475610(void)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (unsigned int)(teams[DAT_006dc7e0].cash - teams[DAT_006dc7e0].loan) >> 2;
    if ((unsigned int)teams[DAT_006dc7e0].cash < *(int *)(DAT_0069f4e0 + DAT_006dc7e0 * 0xe78)) {
        _f.local_4 = 0;
    }
    else {
        _f.local_4 = _f.local_4 / 0x3e8 * 0x3e8;
        _f.local_4 -= teams[DAT_006dc7e0].loan;
        if (_f.local_4 < 1) {
            _f.local_4 = 0;
        }
    }
    return _f.local_4;
}
