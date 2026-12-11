// MATCH: exact
// Oracle function at virtual address 0x00411980. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
void FUN_004119f0();
void FUN_00504cf0();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void __stdcall FUN_00411980(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004119f0();
    FUN_00504cf0();
    DestroyWindow(DAT_006e932c);
}
