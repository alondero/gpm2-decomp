// MATCH: exact
// Oracle function at virtual address 0x004ad420. Workflow: docs/MATCHING.md

extern int DAT_0053e190;
extern int DAT_0053e194;
extern int DAT_0053e1ac;
extern int DAT_0053e1b4;
extern int DAT_0053e1c4;
extern int DAT_0053e1cc;
int __stdcall FUN_00539b3a();

int FUN_004ad420(int param_1,int param_2,int param_3)
{
    DAT_0053e194 = param_1;
    if ((DAT_0053e1ac == 0) || (*(char *)DAT_0053e1ac == 0)) {
        DAT_0053e1ac = DAT_0053e1cc;
    }
    DAT_0053e1b4 = param_3;
    DAT_0053e1c4 = 0x1004;
    return FUN_00539b3a(&DAT_0053e190);
}
