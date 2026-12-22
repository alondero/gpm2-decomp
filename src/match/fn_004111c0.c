// MATCH: exact
// Oracle function at virtual address 0x004111c0.

extern short DAT_0069f3e0[];

int FUN_004111c0(int team, int param_2)
{
    return *(short *)((char *)DAT_0069f3e0 + team * 3704 + param_2 * 28);
}
