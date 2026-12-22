// MATCH: exact
// Oracle function at virtual address 0x004e2760.

#include "chassis.h"
#include "track.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern short DAT_006b47aa;
extern short DAT_006b479c;

int top_gear_is_wrong(int first, int second)
{
    int i;
    int jj;
    int mm;
    int result_2;

    i = 0;
    jj = 0x64 / ((int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 1);
    result_2 = 0;
    mm = (int)(short)*(short *)((char *)&DAT_006b479c + first * 432 + second * 144 +
        ((int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 2) * 2);
    if ((int)current_track.wing_angle < 0x20)
    {
        if (mm < 0x65 || mm > 0x69)
        {
            result_2 = 1;
        }
    }
    else if ((int)current_track.wing_angle > 0x3c)
    {
        if (mm < 0x5b || mm > 0x5f)
        {
            result_2 = 1;
        }
    }
    else
    {
        if (mm < 0x60 || mm > 0x64)
        {
            result_2 = 1;
        }
    }
    if (mm < 0x59)
    {
        result_2 = 5;
    }
    mm = (int)(short)*(short *)((char *)&DAT_006b479c + first * 432 + second * 144);
    if (mm > 0x14)
    {
        result_2 = 7;
    }
    jj = jj * 130 / 100;
    for (; (int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 2 > i; i = i + 1)
    {
        mm = (int)(short)*(short *)((char *)&DAT_006b479c + ((i + 1) * 2 + first * 432) + second * 144) -
            (int)(short)*(short *)((char *)&DAT_006b479c + (i * 2 + first * 432) + second * 144);
        if (mm > jj)
        {
            result_2 += 2;
        }
    }
    return result_2;
}
