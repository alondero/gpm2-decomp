// MATCH: exact
// Oracle function at virtual address 0x00459650.

#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned short banned_driver_aids;
extern unsigned char tick_cross_pictures;
extern int graphics_buffer;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_driver_aid(unsigned int line, int redraw)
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
    restore_area(local_4c[line + 9] - 0x29, local_4c[line] + 2, 0x28, 0x28);
    if (teams[page_choice_1].line_progress[line] != 0) {
        if ((teams[page_choice_1].line_progress[line] != 0) &&
            ((1 << line &
            (unsigned int)chassis[page_choice_1][page_choice_2].driver_aids) != 0)) {
            draw_picture(1, local_4c[line + 9] - 0x29, local_4c[line] + 2, 0x28, 0x24, &tick_cross_pictures);
        }
        else {
            draw_picture(0, local_4c[line + 9] - 0x29, local_4c[line] + 2, 0x28, 0x24, &tick_cross_pictures);
        }
    }
    if (banned_driver_aids & 1 << line) {
        draw_picture(3, local_4c[line + 9] + 0x41, local_4c[line] + 2, 0x28, 0x2c, graphics_buffer + 15000
            );
    }
    else {
        restore_area(local_4c[line + 9] + 0x41, local_4c[line] + 2, 0x26, 0x28);
    }
    if (redraw != 0) {
        show_area(local_4c[line + 9] - 0x28, local_4c[line] + 2, 0xbe, 0x46);
    }
}
