// MATCH: exact
// Oracle function at virtual address 0x0049d640.
// Local names chosen from the VC2 slot-ordering palette (pp mm jj ww gg tt)
// so hash-bucket allocation matches the oracle layout.

struct pair49d640
{
    short first;
    short second;
};

extern int unused_0;
int wing_angle_for_weather(void);
int wing_reference_angle(void);

struct pair49d640 wing_error(int unused, int x, int y)
{
    int wing_angle_7;
    int mm;
    int wing_angle_9;
    struct pair49d640 result_4;
    int dd;
    int tt;

    dd = 0;
    tt = 0;
    wing_angle_7 = wing_angle_for_weather();
    wing_angle_9 = wing_reference_angle();
    if (wing_angle_7 > x || wing_angle_9 > y)
    {
        if (wing_angle_7 > x)
        {
            mm = wing_angle_7 - x;
        }
        else if (wing_angle_9 > y)
        {
            mm = wing_angle_9 - y;
        }
        mm >>= 2;
        if (mm < 1)
        {
            mm = 1;
        }
        dd -= mm;
        tt -= mm;
    }
    if (wing_angle_7 < x || wing_angle_9 < y)
    {
        if (wing_angle_7 < x)
        {
            mm = x - wing_angle_7;
        }
        else if (wing_angle_9 < y)
        {
            mm = y - wing_angle_9;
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
