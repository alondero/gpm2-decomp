// MATCH: exact
// Oracle function at virtual address 0x00503700. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_005037c0();
int FUN_005039c0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int,int,int,int,int);

void FUN_00503700(int mode)
{
    int callback;

    switch (mode) {
    case 1:
        callback = (int)FUN_005039c0;
        DialogBoxParamA(DAT_006f7348,0x70,DAT_006e932c,callback,mode);
        break;
    case 0x63:
        callback = (int)FUN_005039c0;
        DialogBoxParamA(DAT_006f7348,0x87,DAT_006e932c,callback,mode);
        break;
    case 2:
        callback = (int)FUN_005037c0;
        DialogBoxParamA(DAT_006f7348,0x86,DAT_006e932c,callback,mode);
        break;
    }
}
