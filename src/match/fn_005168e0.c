// MATCH: exact
// Oracle function at virtual address 0x005168e0. Workflow: docs/MATCHING.md

extern int DAT_0054e138;
extern int DAT_006be744;
extern char DAT_006dace0[];
extern int DAT_006e8eec;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern int DAT_0071bfc0;
void FUN_00405b30();
void FUN_00405f00();
void FUN_00406630();
void FUN_00406770();
void FUN_004f7d80();
int FUN_005169e0();
int FUN_00516ab0();
__declspec(dllimport) int __stdcall LoadStringA(int,int,int,int);

void FUN_005168e0(int mode)
{
    struct frame {
        int text;
        int ii;
    } f;

    f.ii = 0;
    DAT_0054e138 = mode;
    FUN_00405b30((int)&DAT_0071bfc0,0xa0,0x70,0,(int)FUN_005169e0,(int)FUN_00516ab0);
    DAT_0071508c |= 0x20;
    DAT_006be744 = mode * 0x16 + 0xca;
    DAT_006e8eec = 0x9c;
    LoadStringA(DAT_006f7348,0x11de,(int)DAT_006dace0,0xff);
    f.text = (int)DAT_006dace0;
    FUN_00405f00(0,f.text,0x57,0x3d,2,0x63,1,0,0);
    for (; f.ii < 4; f.ii++) {
        FUN_00406630(f.ii,8,f.ii * 0x10 + 5,0x8c,0x10);
    }
    FUN_00406770(0);
    FUN_004f7d80(0,DAT_006e932c);
}
