// MATCH: exact
// Oracle function at virtual address 0x0051f4e0.

#include "car.h"

extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern char DAT_0068ec6e;
extern char DAT_006907c2;

void FUN_0051f4e0(int car, int team)
{
    cars[car].x =
        (&DAT_0068ec6a)[*(short *)(&DAT_006907c2 + team * 2) * 7] - 4;
    cars[car].field_508 =
        cars[car].x;
    cars[car].y =
        (&DAT_0068ec6c)[*(short *)(&DAT_006907c2 + team * 2) * 7] - 4;
    cars[car].field_50a =
        cars[car].y;
    cars[car].heading =
        *(unsigned short *)(&DAT_0068ec6e + *(short *)(&DAT_006907c2 + team * 2) * 0xe);
    cars[car].field_02c = 0;
    cars[car].pit_position = *(short *)(&DAT_006907c2 + team * 2) + 1;
    cars[car].pit_progress =
        (short)((cars[car].pit_position * 0xbe) / DAT_0068ec62);
}
