// MATCH: partial
// Oracle function at virtual address 0x0049d640. Workflow: docs/MATCHING.md

struct pair49d640
{
    short first;
    short second;
};

int FUN_004e2bd0(void);
int FUN_004e2c10(void);

struct pair49d640 FUN_0049d640(int unused, int x, int y)
{
    int acc_a;
    int acc_b;
    struct pair49d640 result;
    int bound_y;
    int delta;
    int bound_x;

    acc_a = 0;
    acc_b = 0;
    bound_x = FUN_004e2bd0();
    bound_y = FUN_004e2c10();
    if (bound_x > x || y < bound_y)
    {
        if (bound_x > x)
        {
            delta = bound_x - x;
        }
        else if (y < bound_y)
        {
            delta = bound_y - y;
        }
        delta >>= 2;
        if (delta < 1)
        {
            delta = 1;
        }
        acc_a -= delta;
        acc_b -= delta;
    }
    if (bound_x < x || y > bound_y)
    {
        if (bound_x < x)
        {
            delta = x - bound_x;
        }
        else if (y > bound_y)
        {
            delta = y - bound_y;
        }
        delta >>= 2;
        if (delta < 1)
        {
            delta = 1;
        }
        acc_a -= delta;
        acc_b -= delta;
    }
    if (x >= y)
    {
        delta = x - y;
    }
    else
    {
        delta = y - x;
    }
    if (delta > 0x14)
    {
        acc_a -= delta - 0xa;
    }
    result.first = (short)acc_a;
    result.second = (short)acc_b;
    return result;
}
