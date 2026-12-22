// MATCH: exact
// Oracle function at virtual address 0x00464a80.

#include "team.h"

extern int unused_0;
extern char DAT_0069f03d[];

int FUN_00464a80(int team, int other_team, int component)
{
#pragma pack(push, 1)
    struct {
        int part_owned;
        int i;
        int part_owned_2;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    if (component >= 0x13) {
        if (((unsigned char (*)[3704])(DAT_0069f03d + component))[other_team][0] < ((unsigned char (*)[3704])(DAT_0069f03d + component))[team][0]) {
            ((char (*)[3704])(DAT_0069f03d + component))[other_team][0] = ((char (*)[3704])(DAT_0069f03d + component))[team][0];
        }
    }
    else {
        _f.part_owned_2 = (int)(teams[team].part_owned[component]);
        _f.part_owned = (int)(teams[other_team].part_owned[component]);
        for (; _f.i < 0x10; _f.i++) {
            if ((*(unsigned char *)(_f.part_owned) + 0) >= *(unsigned char *)(_f.part_owned_2)) {
                *(char *)(_f.part_owned) = *(char *)(_f.part_owned_2);
            }
            _f.part_owned_2++;
            _f.part_owned++;
        }
    }
    return 0;
}
