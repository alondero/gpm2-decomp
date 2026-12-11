// MATCH: exact
// Oracle function at virtual address 0x004ee750. Workflow: docs/MATCHING.md

__declspec(dllimport) int __stdcall GlobalUnlock(int);
__declspec(dllimport) int __stdcall GlobalFree(int);

void FUN_004ee750(int *param_1)
{
    if (param_1[1] != 0) {
        GlobalUnlock(param_1[1]);
        GlobalFree(param_1[1]);
    }
}
