// MATCH: exact
// Oracle function at virtual address 0x00412f40.

#define WIN32_LEAN_AND_MEAN
#define _ltoa _ltoa_hidden
#define atol atol_hidden
#include <windows.h>
#undef _ltoa
#undef atol

extern int DAT_0053e044;
extern unsigned char grouped_text;
extern unsigned int main_window;
extern int app_instance;
extern char s_EditAmount_00715cb8[];
unsigned int FUN_00412fd0();
int _ltoa();
int atol();

int FUN_00412f40(long param_1, int param_2, int param_3)
{
    long result;

    _ltoa(param_1, &grouped_text, 10);
    DAT_0053e044 = (void *)FUN_00412fd0;
    DialogBoxParamA(app_instance, s_EditAmount_00715cb8, main_window, DAT_0053e044, 0);
    result = atol(&grouped_text);
    if (param_2 < result) {
        return param_2;
    }
    else {
        if (result < param_3) {
            return param_3;
        }
    }
    return result;
}
