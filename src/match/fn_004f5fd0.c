// MATCH: exact
// Oracle function at virtual address 0x004f5fd0. Workflow: docs/MATCHING.md

extern int DAT_00713d40;
extern int DAT_0071b33c;
void FUN_004f60b0();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);

void FUN_004f5fd0()
{
    int aa[4];

    GetClientRect(DAT_00713d40, aa);
    FUN_004f60b0(DAT_0071b33c, aa[0], aa[1], aa[2] - aa[0], aa[3] - aa[1], 0);
}
