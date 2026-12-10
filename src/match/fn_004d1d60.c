// MATCH: exact
// Oracle function at virtual address 0x004d1d60. Workflow: docs/MATCHING.md

extern signed char DAT_00645fca;

int FUN_004d1d60(int arg)
{
    int value;

    value = arg;
    if (DAT_00645fca >= 2)
    {
        if (value < 1)
        {
            ++value;
        }
    }
    return value;
}
