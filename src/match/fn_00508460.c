// MATCH: exact
// Oracle function at virtual address 0x00508460. Workflow: docs/MATCHING.md

extern int DAT_0056c6a0;
__declspec(dllimport) int __stdcall EndDialog(int, int);

void FUN_00508460()
{
    if (DAT_0056c6a0 != 0) {
        EndDialog(DAT_0056c6a0, 0);
    }
}
