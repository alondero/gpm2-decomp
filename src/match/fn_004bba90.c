// MATCH: exact
// Oracle function at virtual address 0x004bba90.

#include "chassis.h"
#include "team.h"

extern int FUN_004e2c10();
extern int rand();

void FUN_004bba90(void)
{
#pragma pack(push, 1)
    struct {
        int seat;
        int team;
        int part;
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control == 1) {
            continue;
        }
        _f.local_4 = FUN_004e2c10();
        _f.local_4 -= teams[_f.team].quality + rand() * 0xa / 0x7fff + 4;
        for (_f.seat = 0; _f.seat < 3; _f.seat++) {
            _f.part = (int)(chassis[_f.team][_f.seat].part);
            *(short *)(_f.part + 0x18) = _f.local_4;
            *(short *)(_f.part + 0x16) = *(short *)(_f.part + 0x18) - 7;
            if (*(short *)(_f.part + 0x16) < 5) {
                *(short *)(_f.part + 0x16) = 5;
            }
        }
    }
}
