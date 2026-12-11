// MATCH: exact
// Oracle function at virtual address 0x0050ac20. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern int DAT_0071b9f0;
extern int DAT_0071b9f4;
extern int DAT_0071b9f8;
int FUN_0050ac70();
int FUN_0050ad10();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_0050ac20()
{
    if (DAT_0057b2ee != 0) {
        FUN_0050ac70();
        DAT_0071b9f0 = (int)FUN_0050ad10;
        DAT_0071b9f4 = SetTimer(0, 0, 0xfa0, DAT_0071b9f0);
        DAT_0071b9f8 = 0;
    }
}
