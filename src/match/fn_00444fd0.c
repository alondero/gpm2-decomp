// MATCH: exact
// Oracle function at virtual address 0x00444fd0.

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
    int local_30_d;
    int r;
    int local_28_d;
    int b;
    int y_a;
    int local_18_c;
    int x_p;
    int local_c_g;
    int this_y;
    int local_20;
    int local_4_l;
    int local_14_c;

    if (ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) {
        local_30_d = 0x270f;
        local_28_d = -1;
        for (r = 0; r < 0xb; r++) {
            if ((char)mouse_is_inside(*(short *)(main_button_x + r * 2), *(short *)(main_button_y + r * 2), *(short *)(main_button_x + r * 2) + 0x3c, *(short *)(main_button_y + r * 2) + 0x2c) != 0) {
                local_28_d = r;
                break;
            }
        }
        page_choice_1 = local_28_d;
        page_choice_2 = mouse_x - *(short *)(main_button_x + local_28_d * 2);
        page_choice_3 = mouse_y - *(short *)(main_button_y + local_28_d * 2);
    }
    if (page_choice_1 != -1) {
        this_y = *(short *)(main_button_y + page_choice_1 * 2);
        local_4_l = *(short *)(main_button_x + page_choice_1 * 2);
        restore_area(local_4_l, this_y, 0x3c, 0x2c);
        local_14_c = mouse_x - page_choice_2;
        local_20 = mouse_y - page_choice_3;
        local_14_c = (local_14_c < 0x242 ? local_14_c : 0x242) > 0 ? (local_14_c < 0x242 ? local_14_c : 0x242) : 0;
        local_20 = (local_20 < 0x19c ? local_20 : 0x19c) > 0x16 ? (local_20 < 0x19c ? local_20 : 0x19c) : 0x16;
        *(short *)(main_button_x + page_choice_1 * 2) = local_14_c;
        *(short *)(main_button_y + page_choice_1 * 2) = local_20;
        x_p = local_14_c < local_4_l ? local_14_c : local_4_l;
        y_a = local_20 < this_y ? local_20 : this_y;
        local_c_g = (local_14_c > local_4_l ? local_14_c : local_4_l) + 0x3c;
        local_18_c = (local_20 > this_y ? local_20 : this_y) + 0x2c;
        for (b = 0; b < 0xb; b++) {
            if ((*(short *)(main_button_x + b * 2) >= x_p && *(short *)(main_button_x + b * 2) <= local_c_g) || (*(short *)(main_button_y + b * 2) >= y_a && *(short *)(main_button_y + b * 2) <= local_18_c) || (*(short *)(main_button_x + b * 2) + 0x3c >= x_p && *(short *)(main_button_x + b * 2) + 0x3c <= local_c_g) || (*(short *)(main_button_y + b * 2) + 0x2c >= y_a && *(short *)(main_button_y + b * 2) + 0x2c <= local_18_c) || page_choice_1 != b) {
                draw_main_button(b);
            }
        }
        draw_main_button(page_choice_1);
        show_area(x_p, y_a, local_c_g - x_p, local_18_c - y_a);
    }
}
