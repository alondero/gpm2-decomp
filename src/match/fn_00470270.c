// MATCH: exact
// Oracle function at virtual address 0x00470270.

extern int DAT_006803b8;
extern int DAT_006803c0;
extern int text_field_flags;
extern char text_field_text;
extern int (*page_handler)();
extern int (*panel_handler)();
extern char menu_mode;
extern char ui_mode;
extern int pressed_key;
extern int panel_control;
extern int active_control;
int FUN_00470430(char *text, unsigned int param_2);
int memmove();
int strcpy();
int strlen();

void FUN_00470270(int param_1)
{
    int count;

    ui_mode = menu_mode;
    if ((param_1 == 1) && ((&text_field_text)[0] != 0)) {
        if ((text_field_flags & 8) != 0) {
            strcpy(DAT_006803b8, &text_field_text);
        }
        else {
            count = 0;
            while (((int)strlen(&text_field_text) > count) && ((&text_field_text)[count] != 0)) {
                if ((&text_field_text)[count] == ',') {
                    memmove(&text_field_text + count, &(&text_field_text)[count + 1], strlen(&(&text_field_text)[count + 1]) + 1);
                }
                else {
                    count = count + 1;
                }
            }
            strcpy(DAT_006803b8, &text_field_text);
        }
    }
    FUN_00470430(DAT_006803b8, text_field_flags | 2);
    pressed_key = 0;
    if (ui_mode == '\n') {
        if (panel_control == -1) {
            panel_control = DAT_006803c0;
            (*panel_handler)();
            panel_control = 0xffffffff;
            (*panel_handler)();
        }
        else {
            panel_control = DAT_006803c0;
            (*panel_handler)();
        }
    }
    else if (active_control == -1) {
        active_control = DAT_006803c0;
        (*page_handler)();
        active_control = 0xffffffff;
        (*page_handler)();
    }
    else {
        active_control = DAT_006803c0;
        (*page_handler)();
    }
    panel_control = 9999;
    active_control = 9999;
}
