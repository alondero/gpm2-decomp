// MATCH: exact
// Oracle function at virtual address 0x00538980. Workflow: docs/MATCHING.md

extern int DAT_0057b2c0;
void FUN_00509b10();
void FUN_00538a00();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_00538980(int param_1)
{
    int pp;

    FUN_00538a00();
    if (param_1 == 1) {
        SetTimer(DAT_0057b2c0, 0x11, 0x3c, 0);
    } else {
        SetTimer(DAT_0057b2c0, 0x11, 0x3e8, 0);
    }
    FUN_00509b10("timer started!");
}
