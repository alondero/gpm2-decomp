// MATCH: exact
// Oracle function at virtual address 0x00508460.

extern int closing_dialog;
__declspec(dllimport) int __stdcall EndDialog(int, int);

void FUN_00508460()
{
    if (closing_dialog != 0) {
        EndDialog(closing_dialog, 0);
    }
}
