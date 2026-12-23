// MATCH: exact
// Oracle function at virtual address 0x00470100.

extern int unused_0;
extern int text_field_cursor;
extern int text_field_left;
extern int text_field_top;
extern int text_field_right;
extern int text_field_bottom;
extern int text_field_text_x;
extern int text_field_flags;
extern char text_field_is_fresh;
extern char text_field_text[];
extern int page_handler;
extern int panel_handler;
extern int mouse_x;
extern int mouse_y;
extern char ui_mode;
extern int pressed_key;
extern int panel_control;
extern int active_control;
extern int label_letter_width(char);
extern int panel_mouse_down();
extern int page_mouse_down();
extern int finish_text_field();
extern int draw_text_field();
extern int strlen();

void place_text_cursor(void)
{
    int local_1;
    int the_length;
    int text_field_text_x_k;

    if (text_field_left <= mouse_x && text_field_right >= mouse_x && text_field_top <= mouse_y && text_field_bottom >= mouse_y) {
        the_length = strlen((int)text_field_text);
        text_field_text_x_k = text_field_text_x;
        local_1 = 0;
        text_field_cursor = 0;
        while (the_length-- >= 0 && text_field_text_x_k <= mouse_x) {
            text_field_cursor = local_1;
            text_field_text_x_k += label_letter_width(*(char *)(text_field_text + local_1++));
        }
        draw_text_field((int)text_field_text, text_field_flags | 7);
        text_field_is_fresh = 0;
    }
    else {
        if ((text_field_flags & 0x10) != 0) {
            pressed_key = 0;
            finish_text_field(1);
            if (ui_mode == 0xa) {
                if (panel_control != 0x270f) {
                    (*(int (*)())panel_handler)();
                    panel_control = 0x270f;
                }
                panel_mouse_down();
            }
            else {
                if (active_control != 0x270f) {
                    (*(int (*)())page_handler)();
                    active_control = 0x270f;
                }
                page_mouse_down();
            }
        }
    }
}
