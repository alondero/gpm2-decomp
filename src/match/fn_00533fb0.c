// MATCH: exact
// Oracle function at virtual address 0x00533fb0. Workflow: docs/MATCHING.md

extern int DAT_005424ec;
extern int DAT_0054b97c;
void FUN_005352d0();
__declspec(dllimport) int __stdcall FreeLibrary(int);

void FUN_00533fb0()
{
    FUN_005352d0(DAT_005424ec, 0x465, 0, 0);
    if (DAT_0054b97c != 0) {
        FreeLibrary(DAT_0054b97c);
    }
}
