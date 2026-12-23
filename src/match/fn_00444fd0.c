// MATCH: exact
// Oracle function at virtual address 0x00444fd0.

#include "control.h"

extern int page_flags;
extern int page_choice_2;
extern int page_choice_3;
extern char main_button_x[];
extern int page_choice_1;
extern char main_button_y[];
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int panel_flags;
extern int mouse_is_inside();
extern int draw_main_button();
extern int show_area();
extern int restore_area();

void drag_main_button(void)
{
    int unread;
    int r;
    int counter_k;
    int b;
    int y_a;
    int area_bottom_5;
    int x_p;
    int area_right_5;
    int this_y;
    int the_button_y;
    int this_start_x;
    int the_button_x;

    if (flag_is_set(1)) {
        unread = 0x270f;
        counter_k = -1;
        for (r = 0; r < 0xb; r++) {
            if ((char)mouse_is_inside(*(short *)(main_button_x + r * 2), *(short *)(main_button_y + r * 2), *(short *)(main_button_x + r * 2) + 0x3c, *(short *)(main_button_y + r * 2) + 0x2c) != 0) {
                counter_k = r;
                break;
            }
        }
        page_choice_1 = counter_k;
        page_choice_2 = mouse_x - *(short *)(main_button_x + counter_k * 2);
        page_choice_3 = mouse_y - *(short *)(main_button_y + counter_k * 2);
    }
    if (page_choice_1 != -1) {
        this_y = *(short *)(main_button_y + page_choice_1 * 2);
        this_start_x = *(short *)(main_button_x + page_choice_1 * 2);
        restore_area(this_start_x, this_y, 0x3c, 0x2c);
        the_button_x = mouse_x - page_choice_2;
        the_button_y = mouse_y - page_choice_3;
        the_button_x = (the_button_x < 0x242 ? the_button_x : 0x242) > 0 ? (the_button_x < 0x242 ? the_button_x : 0x242) : 0;
        the_button_y = (the_button_y < 0x19c ? the_button_y : 0x19c) > 0x16 ? (the_button_y < 0x19c ? the_button_y : 0x19c) : 0x16;
        *(short *)(main_button_x + page_choice_1 * 2) = the_button_x;
        *(short *)(main_button_y + page_choice_1 * 2) = the_button_y;
        x_p = the_button_x < this_start_x ? the_button_x : this_start_x;
        y_a = the_button_y < this_y ? the_button_y : this_y;
        area_right_5 = (the_button_x > this_start_x ? the_button_x : this_start_x) + 0x3c;
        area_bottom_5 = (the_button_y > this_y ? the_button_y : this_y) + 0x2c;
        for (b = 0; b < 0xb; b++) {
            if ((*(short *)(main_button_x + b * 2) >= x_p && *(short *)(main_button_x + b * 2) <= area_right_5) || (*(short *)(main_button_y + b * 2) >= y_a && *(short *)(main_button_y + b * 2) <= area_bottom_5) || (*(short *)(main_button_x + b * 2) + 0x3c >= x_p && *(short *)(main_button_x + b * 2) + 0x3c <= area_right_5) || (*(short *)(main_button_y + b * 2) + 0x2c >= y_a && *(short *)(main_button_y + b * 2) + 0x2c <= area_bottom_5) || page_choice_1 != b) {
                draw_main_button(b);
            }
        }
        draw_main_button(page_choice_1);
        show_area(x_p, y_a, area_right_5 - x_p, area_bottom_5 - y_a);
    }
}
