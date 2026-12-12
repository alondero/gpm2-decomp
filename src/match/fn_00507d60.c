// MATCH: exact
// Oracle function at virtual address 0x00507d60. Workflow: docs/MATCHING.md

extern int DAT_0055d5c0;
extern int DAT_0055d5c4;
extern int DAT_0055d5c8;
extern int DAT_0055d5cc;
extern int DAT_0055d5d0;
extern int DAT_0055d69c;
extern int DAT_0057b2c0;
extern int DAT_0057b2e6;
extern unsigned char DAT_0066dc37;
extern int DAT_0071b948;
extern int DAT_0071b94c;
extern int DAT_0071b974;
int FUN_00507650();
int FUN_00507e90();
int FUN_0050a690();
int FUN_0050ab10();
int FUN_0050ab80();
int FUN_00509e50();
int strcpy();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance,int name,int owner,int proc,int param);
__declspec(dllimport) int __stdcall GetWindowLongA(int window,int index);
__declspec(dllimport) int __stdcall SetTimer(int window,int id,int interval,int proc);

int FUN_00507d60(int param_1,int param_2,int param_3)
{
    int owner;

    owner = DAT_0057b2c0;
    if (DAT_0071b974 != 0) {
        return 0;
    }
    FUN_00507e90();
    strcpy((char *)&DAT_0055d5c0 + 0x14,param_1);
    DAT_0055d5c0 = (int)FUN_00507650;
    DAT_0055d5c4 = CreateDialogParamA(GetWindowLongA(owner,-6),0x6d,owner,DAT_0055d5c0,2);
    DAT_0055d5cc = param_2;
    DAT_0055d69c = param_3;
    DAT_0055d5c8 = 0;
    DAT_0055d5d0 = 0;
    if (FUN_0050ab80() == 0) {
        FUN_0050ab10();
        DAT_0055d5d0 = 1;
    }
    FUN_00509e50(0x7f02);
    DAT_0071b948 = (int)FUN_0050a690;
    if (DAT_0057b2e6 == 0 || DAT_0066dc37 != 0) {
        DAT_0071b94c = SetTimer(0,1,0x61a8,DAT_0071b948);
    } else {
        DAT_0071b94c = SetTimer(0,1,0x3a98,DAT_0071b948);
    }
    return DAT_0055d5c4;
}
