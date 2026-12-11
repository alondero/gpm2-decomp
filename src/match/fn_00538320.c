// MATCH: exact
// Oracle function at virtual address 0x00538320. Workflow: docs/MATCHING.md

extern int DAT_0071eaa4;

int FUN_00538320()
{
    int pp;
    int aa[11];

    aa[0] = 0x28;
    pp = (*(int (__stdcall **)(int, int *, int))(*(int *)DAT_0071eaa4 + 0x38))(DAT_0071eaa4, aa, 1);
    return aa[2];
}
