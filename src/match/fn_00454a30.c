// MATCH: exact
// Oracle function at virtual address 0x00454a30.

#include "chassis.h"

extern int unused_0;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int scratch_buffer;
extern int load_file_block();
extern int draw_picture();
extern int show_area();
extern int fitted_part();
extern int copy_to_saved_screen();
extern int newest_part();
extern int sprintf();
extern int strcpy();

void FUN_00454a30(int param_1, int param_2, int redraw)
{
    int local_30;
    int local_21;
    int i;
    int local_5;
    char name_a[20];
    int local_14;
    int k;
    int the_x;
    int local_2c;
    int local_23;
    int local_2;
    int part_k;
    int local_78;
    int local_15;
    int local_4;
    int the_y;
    int local_9;
    int local_22;
    int local_16;
    int local_3;
    int j;
    int height_8;
    int local_8;
    int local_17;
    int the_width;
    int local_7;
    int local_13;

    the_x = 0x280;
    local_2 = 0;
    the_y = 0x1e0;
    local_3 = 0;
    k = param_1;
    local_22 = 0x94;
    local_16 = 0x12c;
    local_21 = 0x148;
    local_15 = 0x1cd;
    local_30 = 0xec;
    local_2c = 0x12c;
    local_23 = 0x6d;
    local_17 = 0x96;
    local_7 = 0x4d;
    local_78 = 0x4e;
    local_5 = 0x41;
    local_4 = 0x41;
    local_14 = 0x49;
    local_9 = 0x2f;
    local_13 = 0x40;
    local_8 = 0x4b;
    for (; ((&param_2)[0] + 0) >= k; k++) {
        if (page_context == 6) {
            part_k = newest_part(page_choice_1, k + 0xb);
        }
        else {
            part_k = fitted_part(page_choice_1, page_choice_2, k + 0xb, 0, 2);
        }
        sprintf((int)name_a, "extover%d.edy", k);
        switch (k) {
        case 1:
            i = 0x145;
            j = 0x92;
            the_width = 0x5d;
            height_8 = 0x4d;
            i = 0x1ba;
            j = 0x8c;
            break;
        case 7:
            part_k = fitted_part(page_choice_1, page_choice_2, 0xd, 0, 2);
            strcpy((int)name_a, "extover2.edy");
        case 2:
            if (chassis[page_choice_1][page_choice_2].part[18] == 1) {
                strcpy((int)name_a, "extovera.edy");
            }
            i = 0xf2;
            j = 0x11b;
            the_width = 0xb8;
            height_8 = 0x83;
            break;
        case 3:
            i = 0x1fb;
            j = 0x42;
            the_width = 0x6a;
            height_8 = 0x50;
            break;
        case 6:
            i = 0xf0;
            j = 0xd7;
            the_width = 0x99;
            height_8 = 0x61;
            i = 0x16f;
            j = 0xd1;
            break;
        default:
            i = 0;
            break;
        }
        if (i != 0) {
            load_file_block((int)name_a, scratch_buffer, (unsigned short)((height_8 & 0xffff) * (the_width & 0xffff)), part_k);
            draw_picture(0, i, j, the_width, height_8, scratch_buffer);
            the_x = (&the_x)[0] < i ? (&the_x)[0] : i;
            the_y = (&the_y)[0] < j ? (&the_y)[0] : j;
            local_2 = the_width * 1 + i > local_2 ? the_width * 1 + i : local_2;
            local_3 = height_8 + j > local_3 ? height_8 + j : local_3;
            copy_to_saved_screen(i, j, the_width, height_8);
        }
    }
    if (redraw != 0) {
        show_area(the_x, the_y, local_2 - the_x, local_3 - the_y);
    }
}
