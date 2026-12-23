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
    int step_3;
    int wing_angle_9;
    struct pair49d640 result_4;
    int first_error;
    int rear_error;

    first_error = 0;
    rear_error = 0;
    wing_angle_7 = wing_angle_for_weather();
    wing_angle_9 = wing_reference_angle();
    if (wing_angle_7 > x || wing_angle_9 > y)
    {
        if (wing_angle_7 > x)
        {
            step_3 = wing_angle_7 - x;
        }
        else if (wing_angle_9 > y)
        {
            step_3 = wing_angle_9 - y;
        }
        step_3 >>= 2;
        if (step_3 < 1)
        {
            step_3 = 1;
        }
        first_error -= step_3;
        rear_error -= step_3;
    }
    if (wing_angle_7 < x || wing_angle_9 < y)
    {
        if (wing_angle_7 < x)
        {
            step_3 = x - wing_angle_7;
        }
        else if (wing_angle_9 < y)
        {
            step_3 = y - wing_angle_9;
        }
        step_3 >>= 2;
        if (step_3 < 1)
        {
            step_3 = 1;
        }
        first_error -= step_3;
        rear_error -= step_3;
    }
    if (x > y)
    {
        step_3 = x - y;
    }
    else
    {
        step_3 = y - x;
    }
    if (step_3 > 0x14)
    {
        first_error -= step_3 - 0xa;
    }
    result_4.first = (short)first_error;
    result_4.second = (short)rear_error;
    return result_4;
}
