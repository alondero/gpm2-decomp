// MATCH: exact
// Oracle function at virtual address 0x005082b0. Workflow: docs/MATCHING.md

extern int DAT_0056c6a8;
extern int DAT_0057b2c0;
extern int DAT_0057b2c4;
int FUN_005082f0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_005082b0(int param_1)
{
    int aa;

    DAT_0056c6a8 = param_1;
    aa = (int)FUN_005082f0;
    DialogBoxParamA(DAT_0057b2c4, 0x71, DAT_0057b2c0, aa, 0);
}
