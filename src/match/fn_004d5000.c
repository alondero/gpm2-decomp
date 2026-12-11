// MATCH: exact
// Oracle function at virtual address 0x004d5000. Workflow: docs/MATCHING.md

extern char DAT_005c9495;
extern int DAT_0053e458;
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_004d5040();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, char *, int, int, int);

void FUN_004d5000()
{
    DAT_005c9495 = 0;
    DAT_0053e458 = (int)FUN_004d5040;
    DialogBoxParamA(DAT_006f7348, "DRIVER_EDIT", DAT_006e932c, DAT_0053e458, 0);
}
