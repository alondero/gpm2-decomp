// MATCH: exact
// Oracle function at virtual address 0x0046f600.

#include "control.h"

extern unsigned int DAT_0068039c;
extern unsigned char DAT_00690a10;
extern unsigned int control_count;
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0046f3a0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6,
    char *param_7, unsigned int param_8)
{
    FUN_0044e800(0, param_1, param_2, param_3 - param_1, param_4 - param_2);
    strcpy(&DAT_00690a10 + (control_count - 1) * 50, param_7);
    page_controls[control_count - 1].type = 3;
    page_controls[control_count - 1].text_x = param_6;
    page_controls[control_count - 1].field_20 = param_8;
    page_controls[control_count - 1].field_38 = param_3;
    if (param_5 == 0) {
        page_controls[control_count - 1].field_24 = param_2 + 2;
    }
    else {
        page_controls[control_count - 1].field_24 = param_5;
    }
    FUN_0046f3a0(control_count - 1, param_6, param_7, param_8);
    DAT_0068039c = 0;
}
