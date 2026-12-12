// MATCH: exact
// Oracle function at virtual address 0x00509c50. Workflow: docs/MATCHING.md

extern char DAT_0055d414;
extern int DAT_0055d5cc;
extern int DAT_0055d69c;
extern int DAT_0055dc38;
extern int DAT_0057b2c0;
extern int DAT_0057b2ca;
extern int (*DAT_0057b2f6)();
extern int DAT_00690a00;
extern int DAT_006973c0;
extern int DAT_0071b978;
extern char DAT_0071b98c;
extern int DAT_0071b9a0;
extern int DAT_0071b9a4;
extern int DAT_0071b9a8;
int FUN_00450a70();
int FUN_00507650();
void FUN_005080d0();
void __fastcall FUN_0053a4e0(int value);
int FUN_0053a4f0();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance,int name,int owner,int proc,int param);
__declspec(dllimport) int __stdcall DestroyWindow(int window);

void FUN_00509c50(void)
{
    struct frame {
        int cb;
        char qq[8];
        char pad[12];
        int rr;
        int owner;
        int state;
    } f;


    f.owner = DAT_0057b2c0;
    DAT_0071b98c = 1;
    DAT_0071b978 = 1;
    FUN_005080d0();
    DAT_0055d5cc = 1;
    DAT_0055d69c = 0;
    f.state = DAT_0057b2ca;
    FUN_0053a4e0(DAT_0071b9a4);
    f.cb = (int)FUN_00507650;
    DAT_0071b9a8 = CreateDialogParamA(0,0x6d,f.owner,f.cb,0);
    f.rr = FUN_0053a4f0(*(int *)(f.state + 0x866),0,DAT_0071b9a0,0);
    DestroyWindow(DAT_0071b9a8);
    DAT_0071b98c = 0;
    DAT_0055d414 = 0;
    DAT_0071b978 = 0;
    *(int *)(f.qq + 2) = DAT_0055dc38;
    DAT_0057b2f6(f.qq,0);
    FUN_00450a70();
    DAT_00690a00 = 0x10;
    DAT_006973c0 = 3;
}
