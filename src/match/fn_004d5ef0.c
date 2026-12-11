// MATCH: exact
// Oracle function at virtual address 0x004d5ef0. Workflow: docs/MATCHING.md

extern int DAT_0053e458;
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_004d5f30();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_004d5ef0()
{
    goto done;
    DAT_0053e458 = (int)FUN_004d5f30;
    DialogBoxParamA(DAT_006f7348, "CHEATING", DAT_006e932c, DAT_0053e458, 0);
done:
    ;
}
