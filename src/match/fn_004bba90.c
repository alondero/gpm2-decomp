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
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.local_c = 0; _f.local_c < 0xd; _f.local_c++) {
        if (teams[_f.local_c].control == 1) {
            continue;
        }
        _f.local_4 = FUN_004e2c10();
        _f.local_4 -= teams[_f.local_c].quality + rand() * 0xa / 0x7fff + 4;
        for (_f.local_10 = 0; _f.local_10 < 3; _f.local_10++) {
            _f.local_8 = (int)(chassis[_f.local_c][_f.local_10].part);
            *(short *)(_f.local_8 + 0x18) = _f.local_4;
            *(short *)(_f.local_8 + 0x16) = *(short *)(_f.local_8 + 0x18) - 7;
            if (*(short *)(_f.local_8 + 0x16) < 5) {
                *(short *)(_f.local_8 + 0x16) = 5;
            }
        }
    }
}
