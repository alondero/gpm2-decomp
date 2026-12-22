// MATCH: exact
// Oracle function at virtual address 0x00458be0.

#include "chassis.h"

extern unsigned char DAT_00680420;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00458be0(int param_1)
{
    restore_area(0xf, 0x65, 200, 0xc);
    draw_picture(0, (int)chassis[page_choice_1][page_choice_2].centre_of_gravity, 0x65,
        0x14, 0xc, &DAT_00680420);
    if (param_1 != 0) {
        show_area(0xf, 0x65, 200, 0xd);
    }
}
