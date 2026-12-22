// MATCH: exact
// Oracle function at virtual address 0x0049d640.
// Local names chosen from the VC2 slot-ordering palette (pp mm jj ww gg tt)
// so hash-bucket allocation matches the oracle layout.

struct pair49d640
{
    short first;
    short second;
};

int wing_angle_for_weather(void);
int wing_reference_angle(void);

struct pair49d640 FUN_0049d640(int unused, int x, int y)
{
    int pp;
    int mm;
    int jj;
    struct pair49d640 result_4;
    int dd;
    int tt;

    dd = 0;
    tt = 0;
    pp = wing_angle_for_weather();
    jj = wing_reference_angle();
    if (pp > x || jj > (y + 0))
    {
        if (pp > x)
        {
            mm = pp - x;
        }
        else if (jj > (y + 0))
        {
            mm = jj - y;
        }
        mm >>= 2;
        if (mm < 1)
        {
            mm = 1;
        }
        dd -= mm;
        tt -= mm;
    }
    if (pp < x || jj < (y + 0))
    {
        if (pp < x)
        {
            mm = x - pp;
        }
        else if (jj < (y + 0))
        {
            mm = y - jj;
        }
        mm >>= 2;
        if (mm < 1)
        {
            mm = 1;
        }
        dd -= mm;
        tt -= mm;
    }
    if (x > y)
    {
        mm = x - y;
    }
    else
    {
        mm = y - x;
    }
    if (mm > 0x14)
    {
        dd -= mm - 0xa;
    }
    result_4.first = (short)dd;
    result_4.second = (short)tt;
    return result_4;
}
