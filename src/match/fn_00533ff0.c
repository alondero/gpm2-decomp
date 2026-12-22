// MATCH: exact
// Oracle function at virtual address 0x00533ff0.

extern int DAT_0054cc2c;
extern int connection_window;
extern int DAT_005488f8;
extern unsigned char dde_dialog_result;
int FUN_005361a0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int FUN_00533ff0()
{
    DAT_0054cc2c = (int)FUN_005361a0;
    DialogBoxParamA(DAT_005488f8, 0x66, connection_window, DAT_0054cc2c, 0);
    return dde_dialog_result;
}
