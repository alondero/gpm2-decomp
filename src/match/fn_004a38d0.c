// MATCH: exact
// Oracle function at virtual address 0x004a38d0.

#include "car.h"

extern char DAT_00638d00[];
extern short DAT_00645d00;
extern int DAT_006be730;
extern int DAT_006be734;
extern int FUN_004091c0();
extern int FUN_0044d6a0();
extern int FUN_0049d850();
extern int FUN_004a1b80();

void FUN_004a38d0(void)
{
#pragma pack(push, 1)
    struct {
        char local_1c[2];
        short local_1a;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = (int)&cars[DAT_00645d00];
    _f.local_10 = (int)&cars[DAT_00645d00].y;
    _f.local_4 = DAT_006be730 - 4;
    _f.local_8 = DAT_006be734 - 4;
    *(int *)_f.local_1c = FUN_004a1b80(DAT_00645d00, cars[DAT_00645d00].lane_offset);
    _f.local_14 = *(short *)_f.local_1c;
    _f.local_18 = _f.local_1a;
    FUN_0049d850(_f.local_14, _f.local_18, 8, 8);
    FUN_004091c0(cars[DAT_00645d00].heading, _f.local_14, _f.local_18, 8, 8, (int)DAT_00638d00);
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
}
