// MATCH: exact
// Oracle function at virtual address 0x004ce4c0. Workflow: docs/MATCHING.md

int FUN_004ce4c0(int index)
{
    if (index == 8 || index == 0x10 || index == 9)
    {
        return 0;
    }
    else
    {
        return 1;
    }
}
