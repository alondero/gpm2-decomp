// MATCH: exact
// Oracle function at virtual address 0x0044d950. Workflow: docs/MATCHING.md

extern int DAT_006973cc;
extern int DAT_006973d0;
extern int DAT_006973d4;
int FUN_0044d9a0();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);

void FUN_0044d950(int param_1)
{
    DAT_006973cc = param_1 & 0xffff;
    DAT_006973d0 = (int)FUN_0044d9a0;
    DAT_006973d4 = GetWindowLongA(DAT_006973cc, -4);
    SetWindowLongA(DAT_006973cc, -4, DAT_006973d0);
}
