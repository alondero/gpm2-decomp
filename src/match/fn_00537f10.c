// MATCH: exact
// Oracle function at virtual address 0x00537f10. Workflow: docs/MATCHING.md

extern int DAT_0071eaa4;

int FUN_00537f10()
{
    int pp;

    pp = 0x80004005;
    if (DAT_0071eaa4 != 0) {
        pp = (*(int (__stdcall **)(int))(*(int *)DAT_0071eaa4 + 0x10))(DAT_0071eaa4);
    }
    return pp;
}
