// MATCH: exact
// Oracle function at virtual address 0x004e2760.

#include "chassis.h"
#include "track.h"

extern int unused_0;
extern short DAT_006b47aa;
extern short DAT_006b479c;

int FUN_004e2760(int first, int second)
{
    int ww;
    int jj;
    int mm;
    int pp;

    ww = 0;
    jj = 0x64 / ((int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 1);
    pp = 0;
    mm = (int)(short)*(short *)((char *)&DAT_006b479c + first * 432 + second * 144 +
        ((int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 2) * 2);
    if ((int)current_track.wing_angle < 0x20)
    {
        if (mm < 0x65 || mm > 0x69)
        {
            pp = 1;
        }
    }
    else if ((int)current_track.wing_angle > 0x3c)
    {
        if (mm < 0x5b || mm > 0x5f)
        {
            pp = 1;
        }
    }
    else
    {
        if (mm < 0x60 || mm > 0x64)
        {
            pp = 1;
        }
    }
    if (mm < 0x59)
    {
        pp = 5;
    }
    mm = (int)(short)*(short *)((char *)&DAT_006b479c + first * 432 + second * 144);
    if (mm > 0x14)
    {
        pp = 7;
    }
    jj = jj * 130 / 100;
    for (; (int)(short)*(short *)((char *)&DAT_006b47aa + first * 432 + second * 144) - 2 > ww; ww = ww + 1)
    {
        mm = (int)(short)*(short *)((char *)&DAT_006b479c + ((ww + 1) * 2 + first * 432) + second * 144) -
            (int)(short)*(short *)((char *)&DAT_006b479c + (ww * 2 + first * 432) + second * 144);
        if (mm > (jj + 0))
        {
            pp += 2;
        }
    }
    return pp;
}
