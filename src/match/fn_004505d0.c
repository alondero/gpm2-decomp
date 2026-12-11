// MATCH: exact
// Oracle function at virtual address 0x004505d0. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
extern char DAT_006e8ef0;
extern int DAT_006be6f4;
extern int DAT_00695f04;
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_004505d0()
{
    SetTimer(DAT_006e932c, 0xa, 0x1f4, 0);
    if (DAT_006e8ef0 == 0xa) {
        (*(void (*)())DAT_006be6f4)();
    } else {
        (*(void (*)())DAT_00695f04)();
    }
}
