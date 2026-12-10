// MATCH: exact
// Oracle function at virtual address 0x004ce400. Workflow: docs/MATCHING.md

extern unsigned char DAT_00715f80[];

int FUN_004ce4c0(int index);
int FUN_0045b630(int first, int second, int index, int zero, int *out);

int FUN_004ce400(int first, int second, int index)
{
    int local;

    if (!FUN_004ce4c0(index))
    {
        return 0;
    }
    else if (index == 0x11)
    {
        FUN_0045b630(first, second, index, 0, &local);
        if (local == 0)
        {
            return 0;
        }
    }
    else if (index == 0xf)
    {
        FUN_0045b630(first, second, index, 0, &local);
        if ((int)DAT_00715f80[index] - 1 == local)
        {
            return 0;
        }
    }
    return 1;
}
