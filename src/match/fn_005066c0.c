// MATCH: exact
// Oracle function at virtual address 0x005066c0. Workflow: docs/MATCHING.md

extern int DAT_0057b2d2;
__declspec(dllimport) int __stdcall DestroyWindow(int);

int FUN_005066c0()
{
    if (DAT_0057b2d2 != 0) {
        DestroyWindow(DAT_0057b2d2);
        return 1;
    } else {
        return 0;
    }
}
