// MATCH: exact
// Oracle function at virtual address 0x00412f40.

#define WIN32_LEAN_AND_MEAN
#define _ltoa _ltoa_hidden
#define atol atol_hidden
#include <windows.h>
#undef _ltoa
#undef atol

extern int DAT_0053e044;
extern unsigned char DAT_006dbc60;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
extern char s_EditAmount_00715cb8[];
unsigned int FUN_00412fd0();
int _ltoa();
int atol();

int FUN_00412f40(long param_1, int param_2, int param_3)
{
    long lVar1;

    _ltoa(param_1, &DAT_006dbc60, 10);
    DAT_0053e044 = (void *)FUN_00412fd0;
    DialogBoxParamA(DAT_006f7348, s_EditAmount_00715cb8, DAT_006e932c, DAT_0053e044, 0);
    lVar1 = atol(&DAT_006dbc60);
    if (param_2 < lVar1) {
        return param_2;
    }
    else {
        if (lVar1 < param_3) {
            return param_3;
        }
    }
    return lVar1;
}
