// MATCH: exact
// Oracle function at virtual address 0x0051f4e0.

#include "car.h"

extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern char DAT_0068ec6e;
extern char DAT_006907c2;

void FUN_0051f4e0(int param_1, int param_2)
{
    cars[param_1].x =
        (&DAT_0068ec6a)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] - 4;
    cars[param_1].field_508 =
        cars[param_1].x;
    cars[param_1].y =
        (&DAT_0068ec6c)[*(short *)(&DAT_006907c2 + param_2 * 2) * 7] - 4;
    cars[param_1].field_50a =
        cars[param_1].y;
    cars[param_1].heading =
        *(unsigned short *)(&DAT_0068ec6e + *(short *)(&DAT_006907c2 + param_2 * 2) * 0xe);
    cars[param_1].field_02c = 0;
    cars[param_1].pit_position = *(short *)(&DAT_006907c2 + param_2 * 2) + 1;
    cars[param_1].pit_progress =
        (short)((cars[param_1].pit_position * 0xbe) / DAT_0068ec62);
}
