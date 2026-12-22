// MATCH: exact
// Oracle function at virtual address 0x00459650.

#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned short banned_driver_aids;
extern unsigned char DAT_006b9560;
extern int graphics_buffer;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_00459650(unsigned int param_1, int param_2)
{
    int local_4c [18];

    local_4c[9] = 0x87;
    local_4c[10] = 300;
    local_4c[0xb] = 0x1d1;
    local_4c[0xc] = 0x87;
    local_4c[0xd] = 300;
    local_4c[0xe] = 0x1d1;
    local_4c[0xf] = 0x87;
    local_4c[0x10] = 300;
    local_4c[0x11] = 0x1d1;
    local_4c[0] = 0x78;
    local_4c[1] = 0x78;
    local_4c[2] = 0x78;
    local_4c[3] = 0xd7;
    local_4c[4] = 0xd7;
    local_4c[5] = 0xd7;
    local_4c[6] = 0x136;
    local_4c[7] = 0x136;
    local_4c[8] = 0x136;
    restore_area(local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x28);
    if (teams[page_choice_1].line_progress[param_1] != 0) {
        if ((teams[page_choice_1].line_progress[param_1] != 0) &&
            ((1 << param_1 &
            (unsigned int)chassis[page_choice_1][page_choice_2].driver_aids) != 0)) {
            draw_picture(1, local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x24, &DAT_006b9560);
        }
        else {
            draw_picture(0, local_4c[param_1 + 9] - 0x29, local_4c[param_1] + 2, 0x28, 0x24, &DAT_006b9560);
        }
    }
    if (banned_driver_aids & 1 << param_1) {
        draw_picture(3, local_4c[param_1 + 9] + 0x41, local_4c[param_1] + 2, 0x28, 0x2c, graphics_buffer + 15000
            );
    }
    else {
        restore_area(local_4c[param_1 + 9] + 0x41, local_4c[param_1] + 2, 0x26, 0x28);
    }
    if (param_2 != 0) {
        show_area(local_4c[param_1 + 9] - 0x28, local_4c[param_1] + 2, 0xbe, 0x46);
    }
}
