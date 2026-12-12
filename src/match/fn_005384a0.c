// MATCH: exact
// Oracle function at virtual address 0x005384a0. Workflow: docs/MATCHING.md

extern int DAT_005487d8;
extern int DAT_0071eaa4;
void free();

int FUN_005384a0()
{
    int pp;

    pp = 0x80004005;
    if (DAT_0071eaa4 != 0) {
        if (DAT_005487d8 != 0) {
            free(DAT_005487d8);
            DAT_005487d8 = 0;
        }
        pp = (*(int (__stdcall **)(int))(*(int *)DAT_0071eaa4 + 8))(DAT_0071eaa4);
        DAT_0071eaa4 = 0;
    }
    return pp;
}
