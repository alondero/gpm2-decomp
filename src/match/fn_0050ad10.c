// MATCH: exact
// Oracle function at virtual address 0x0050ad10. Workflow: docs/MATCHING.md

extern int DAT_006be6f0;
extern char DAT_006e8ef0;
extern int DAT_0071b9f8;
int FUN_00509e50();
int FUN_0050ab10();
int FUN_0050ac70();
int FUN_0051e690();
int FUN_00533c90();

void __stdcall FUN_0050ad10(int param_1, int param_2, int param_3, int param_4)
{
    FUN_0050ac70();
    DAT_0071b9f8 = 1;
    if (DAT_006e8ef0 == 10 && DAT_006be6f0 == (int)FUN_0051e690) {
    } else {
        FUN_00533c90(1);
        FUN_00509e50(0x7f02);
        FUN_0050ab10();
    }
}
