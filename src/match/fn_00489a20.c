// MATCH: exact
// Oracle function at virtual address 0x00489a20.

#include "car.h"
#include "chassis.h"

extern char DAT_00718770[];
extern int FUN_004568d0();

int FUN_00489a20(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = FUN_004568d0(*(unsigned char *)(DAT_00718770 + chassis[cars[param_1].team][cars[param_1].seat].part[10]));
    return _f.local_4;
}
