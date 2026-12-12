// MATCH: exact
// Oracle function at virtual address 0x005081b0. Workflow: docs/MATCHING.md

extern int DAT_0055d420;
extern int DAT_0055d424;
extern int DAT_0057b2e6;
extern unsigned char DAT_00589f00[];
int FUN_0044c2b0();
void FUN_00508210();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_005081b0()
{
    FUN_0044c2b0();
    goto done;
    if ((unsigned char)DAT_00589f00[DAT_0057b2e6 * 34] == 1) {
        DAT_0055d420 = (int)FUN_00508210;
        DAT_0055d424 = SetTimer(0, 1, 0x7d0, DAT_0055d420);
        goto done;
    }
done:
    ;
}
