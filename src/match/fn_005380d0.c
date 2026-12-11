// MATCH: exact
// Oracle function at virtual address 0x005380d0. Workflow: docs/MATCHING.md

extern int DAT_0071eaa4;

int FUN_005380d0(int param_1)
{
    int pp;

    pp = 0x80004005;
    if (DAT_0071eaa4 != 0) {
        pp = (*(int (__stdcall **)(int, int))(*(int *)DAT_0071eaa4 + 0x24))(DAT_0071eaa4, param_1);
    }
    return pp;
}
