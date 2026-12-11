// MATCH: exact
// Oracle function at virtual address 0x0044d190. Workflow: docs/MATCHING.md

extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
void FUN_00509e50();
void FUN_00402aa0();
int FUN_0044d1e0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_0044d190()
{
    int pp;

    FUN_00509e50(0x7f00);
    FUN_00402aa0();
    pp = (int)FUN_0044d1e0;
    DialogBoxParamA(DAT_0057b2c4, 0x68, DAT_0057b2c0, pp, 0);
}
