// MATCH: exact
// Oracle function at virtual address 0x00507e90. Workflow: docs/MATCHING.md

extern int DAT_0055d5c4;
extern int DAT_0055d5c8;
extern int DAT_0055d5d0;
extern int (*DAT_0055d69c)(int);
void FUN_00509e50();
void FUN_0050a6f0();
int FUN_0050ab30();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void FUN_00507e90()
{
    if (DAT_0055d5c4 != 0) {
        DestroyWindow(DAT_0055d5c4);
        DAT_0055d5c4 = 0;
        FUN_0050a6f0();
        FUN_00509e50(0x7f00);
        if (DAT_0055d69c != 0) {
            DAT_0055d69c(DAT_0055d5c8 == 0);
        }
        if (DAT_0055d5d0 != 0) {
            FUN_0050ab30();
        }
    }
}
