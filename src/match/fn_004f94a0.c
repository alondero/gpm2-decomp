// MATCH: exact
// Oracle function at virtual address 0x004f94a0. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
extern int DAT_0058aa14;
extern int DAT_0058aa38;
int FUN_004f94f0();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_004f94a0()
{
    int pp;

    pp = GetWindowLongA(DAT_006e932c, -6);
    DAT_0058aa14 = (int)FUN_004f94f0;
    DialogBoxParamA(pp, 0x6f, DAT_0058aa38, DAT_0058aa14, 0);
}
