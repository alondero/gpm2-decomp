// MATCH: exact
// Oracle function at virtual address 0x00535470. Workflow: docs/MATCHING.md

extern int DAT_0071c804;
extern int DAT_0071c808;
int FUN_005353e0();
int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_00535470(int param_1, int param_2, int param_3)
{
    DdePostAdvise(param_1, param_2, param_3);
    return;
    DAT_0071c804 = (int)FUN_005353e0;
    DAT_0071c808 = SetTimer(0, 1, 0x7d0, DAT_0071c804);
}
