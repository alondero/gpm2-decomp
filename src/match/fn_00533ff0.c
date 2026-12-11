// MATCH: exact
// Oracle function at virtual address 0x00533ff0. Workflow: docs/MATCHING.md

extern int DAT_0054cc2c;
extern int DAT_005424ec;
extern int DAT_005488f8;
extern unsigned char DAT_0054cc30;
int FUN_005361a0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int FUN_00533ff0()
{
    DAT_0054cc2c = (int)FUN_005361a0;
    DialogBoxParamA(DAT_005488f8, 0x66, DAT_005424ec, DAT_0054cc2c, 0);
    return DAT_0054cc30;
}
