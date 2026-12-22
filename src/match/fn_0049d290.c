// MATCH: exact
// Oracle function at virtual address 0x0049d290.

#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern int unused_1;
extern int unused_2;

int FUN_0049d290(int team, int seat)
{
#pragma pack(push, 1)
    struct {
        int part;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.part = (int)(chassis[team][seat].part);
    _f.local_4 = 0;
    _f.local_4 += *(unsigned char *)(_f.part + 1) * 0xe;
    _f.local_4 += *(unsigned char *)(_f.part + 0x11) * 0xa;
    _f.local_4 += *(unsigned char *)(_f.part + 0xc) * 0x19;
    _f.local_4 += *(unsigned char *)(_f.part + 0xb) * 0x12;
    if (engines[teams[team].engine].horsepower - 0x258 > _f.local_4) {
        return 0;
    }
    else {
        return 1;
    }
}
