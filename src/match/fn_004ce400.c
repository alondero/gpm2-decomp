// MATCH: exact
// Oracle function at virtual address 0x004ce400.

extern unsigned char part_count[];

int FUN_004ce4c0(int component);
int part_name(int team, int seat, int component, int zero, int *part);

int FUN_004ce400(int first, int second, int index)
{
    int local;

    if (!FUN_004ce4c0(index))
    {
        return 0;
    }
    else if (index == 0x11)
    {
        part_name(first, second, index, 0, &local);
        if (local == 0)
        {
            return 0;
        }
    }
    else if (index == 0xf)
    {
        part_name(first, second, index, 0, &local);
        if ((int)part_count[index] - 1 == local)
        {
            return 0;
        }
    }
    return 1;
}
