// MATCH: exact
// Oracle function at virtual address 0x00489a20.

#include "car.h"
#include "chassis.h"

extern char DAT_00718770[];
extern int FUN_004568d0();

int FUN_00489a20(int car)
{
#pragma pack(push, 1)
    struct {
        int result;
    } _f;
#pragma pack(pop)

    _f.result = FUN_004568d0(*(unsigned char *)(DAT_00718770 + chassis[cars[car].team][cars[car].seat].part[10]));
    return _f.result;
}
