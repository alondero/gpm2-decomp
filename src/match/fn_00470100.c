// MATCH: exact
// Oracle function at virtual address 0x00470100.

extern int DAT_0068039c;
extern int text_field_left;
extern int text_field_top;
extern int text_field_right;
extern int text_field_bottom;
extern int DAT_006803b0;
extern int text_field_flags;
extern char DAT_006803c9;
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
extern int FUN_00406ec0();
extern int FUN_0044f520();
extern int FUN_00470270();
extern int FUN_00470430();
extern int strlen();

void FUN_00470100(void)
{
    int local_1;
    int the_length;
    int local_2;

    if ((text_field_left + 0) <= mouse_x && (text_field_right + 0) >= mouse_x && text_field_top <= mouse_y && text_field_bottom >= mouse_y) {
        the_length = strlen((int)text_field_text);
        local_2 = DAT_006803b0;
        local_1 = 0;
        DAT_0068039c = 0;
        while (the_length-- >= 0 && local_2 <= mouse_x) {
            DAT_0068039c = local_1;
            local_2 += label_letter_width(*(char *)(text_field_text + local_1++));
        }
        FUN_00470430((int)text_field_text, text_field_flags | 7);
        DAT_006803c9 = 0;
    }
    else {
        if ((text_field_flags & 0x10) != 0) {
            pressed_key = 0;
            FUN_00470270(1);
            if (ui_mode == 0xa) {
                if (panel_control != 0x270f) {
                    (*(int (*)())panel_handler)();
                    panel_control = 0x270f;
                }
                FUN_00406ec0();
            }
            else {
                if (active_control != 0x270f) {
                    (*(int (*)())page_handler)();
                    active_control = 0x270f;
                }
                FUN_0044f520();
            }
        }
    }
}
