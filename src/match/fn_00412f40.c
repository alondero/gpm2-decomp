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
unsigned int ask_amount_dialog();
int _ltoa();
int atol();

int ask_amount(long amount, int lowest, int highest)
{
    long result;

    _ltoa(amount, &grouped_text, 10);
    DAT_0053e044 = (void *)ask_amount_dialog;
    DialogBoxParamA(app_instance, s_EditAmount_00715cb8, main_window, DAT_0053e044, 0);
    result = atol(&grouped_text);
    if (lowest < result) {
        return lowest;
    }
    else {
        if (result < highest) {
            return highest;
        }
    }
    return result;
}
