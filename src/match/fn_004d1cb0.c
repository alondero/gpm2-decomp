// MATCH: exact
// Oracle function at virtual address 0x004d1cb0. Workflow: docs/MATCHING.md

extern signed char DAT_00645fca;

int FUN_004d1cb0(int first, int second, int mode)
{
    int value;

    value = first & 7;
    if (mode == 2 || mode == 0)
    {
        if (second > 2 && value < 4)
        {
            ++value;
        }
    }
    if (mode == 3 || mode == 1)
    {
        if (value != 0)
        {
            --value;
        }
        if (second > 2 && value < 4 && first < 4)
        {
            ++value;
        }
    }
    if (DAT_00645fca >= 2)
    {
        if (value > 0)
        {
            --value;
        }
    }
    return value;
}
