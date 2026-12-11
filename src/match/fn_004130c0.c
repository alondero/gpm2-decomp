// MATCH: exact
// Oracle function at virtual address 0x004130c0. Workflow: docs/MATCHING.md

extern int DAT_0053e044;
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00413100();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_004130c0()
{
    DAT_0053e044 = (int)FUN_00413100;
    DialogBoxParamA(DAT_006f7348, "EditText", DAT_006e932c, DAT_0053e044, 0);
}
