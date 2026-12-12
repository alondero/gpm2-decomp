// MATCH: exact
// Oracle function at virtual address 0x00538210. Workflow: docs/MATCHING.md

extern int DAT_0071eaa4;

int FUN_00538210(int param_1, int param_2, int param_3, int param_4)
{
    int pp;

    pp = 0x80004005;
    if (DAT_0071eaa4 != 0) {
        pp = (*(int (__stdcall **)(int, int, int, int, int))(*(int *)DAT_0071eaa4 + 0x50))(DAT_0071eaa4, param_1, param_2, param_3, param_4);
    }
    return pp;
}
