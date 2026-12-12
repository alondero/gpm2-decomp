// MATCH: exact
// Oracle function at virtual address 0x00504bb0. Workflow: docs/MATCHING.md

extern char DAT_0055d430[];
extern char DAT_0055d44c[];
__declspec(dllimport) int __stdcall GlobalFree(int);

int FUN_00504bb0(int param_1)
{
    if (*(int *)&DAT_0055d430[param_1 * 50] != 0) {
        GlobalFree(*(int *)&DAT_0055d44c[param_1 * 50]);
        *(int *)&DAT_0055d430[param_1 * 50] = 0;
        return 1;
    } else {
        return 0;
    }
}
