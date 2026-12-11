// MATCH: exact
// Oracle function at virtual address 0x004119b0. Workflow: docs/MATCHING.md

void FUN_004119f0();
int FUN_004112e0();
int FUN_00407550();
void FUN_004a2100();
void FUN_00504cf0();
void FUN_0043b8a0();

void __stdcall FUN_004119b0(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004119f0();
    if (FUN_004112e0() != 0) {
        FUN_004a2100(FUN_00407550);
    }
    FUN_00504cf0();
    FUN_0043b8a0();
}
