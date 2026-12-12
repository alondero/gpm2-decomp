// MATCH: exact
// Oracle function at virtual address 0x00512ff0. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern unsigned char DAT_0066dc37;
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
void FUN_00482840(int mask, int now);
void FUN_004039a0();
void FUN_004433b0();
void FUN_0044d6a0(int a1, int a2, int a3, int a4);
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);

void FUN_00512ff0(int object)
{
    int pp;

    LoadStringA(DAT_006f7348,object + 0x44c,DAT_006dace0,0xff);
    pp = (int)DAT_006dace0;
    DAT_006dd4f8 = 0xb;
    if (DAT_0066dc37 == 2) {
        FUN_00482840(0x200,0);
        FUN_004039a0(pp,0x23,0x1b6,0);
    } else {
        FUN_004433b0(pp,0x23,0x1b6,0x87,0);
    }
    FUN_0044d6a0(0x23,0x1b6,0x87,0x10);
}
