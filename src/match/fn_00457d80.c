// MATCH: exact
// Oracle function at virtual address 0x00457d80. Workflow: docs/MATCHING.md

int FUN_00457d80(int value)
{
    int result;

    if (value == -0x69 || value == -0x46)
    {
        result = -3;
    }
    else if (value >= 0x28 && value <= 0x82)
    {
        result = 0;
    }
    else if (value >= 0x82 && value <= 0xb4)
    {
        result = -1;
    }
    else if (value >= 0)
    {
        result = 1;
    }
    else if (value >= -0x46)
    {
        result = 2;
    }
    else
    {
        result = -2;
    }
    return result;
}
