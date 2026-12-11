// MATCH: exact
// Oracle function at virtual address 0x004ee790. Workflow: docs/MATCHING.md

extern int DAT_005b03e4;
__declspec(dllimport) int __stdcall _lopen(int, int);

int FUN_004ee790(int param_1)
{
    DAT_005b03e4 = _lopen(param_1, 0);
    if (DAT_005b03e4 == -1) {
        return -4;
    }
    return 0;
}
