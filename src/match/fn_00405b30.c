// MATCH: exact
// Oracle function at virtual address 0x00405b30.

extern unsigned int panel_draw;
extern unsigned int panel_handler;
extern unsigned int panel_y;
extern unsigned int control_pictures;
extern unsigned int panel_x;
extern unsigned char ui_mode;
extern unsigned int panel_height;
extern unsigned int panel_width;
extern unsigned int DAT_006f7374;
extern unsigned char panel_title;
extern unsigned int panel_control_count;
extern unsigned int panel_flags;
extern unsigned int panel_control;
extern unsigned int panel_event;
extern unsigned char team_bar_shown;
extern unsigned int current_window;
extern unsigned int _DAT_006e8b00;
int FUN_00407980(void);
int FUN_00408280(unsigned int param_1);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00451550(void);
int activate_window(int param_1);
int strcpy();

void open_panel(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6)
{
    if (current_window != 0) {
        activate_window(0);
    }
    FUN_00451550();
    _DAT_006e8b00 = (unsigned int)(unsigned char)team_bar_shown;
    panel_control_count = 0;
    panel_flags = 0;
    panel_event = 0;
    panel_control = 9999;
    panel_draw = param_5;
    panel_handler = param_6;
    strcpy(&panel_title, param_1);
    FUN_00411bf0(&panel_title);
    panel_width = param_2 & 0xffe0;
    panel_height = param_3 & 0xffe0;
    if ((param_4 & 2) != 0) {
        panel_x = 0x28;
    }
    else {
        if ((param_4 & 4) != 0) {
            panel_x = 600 - panel_width;
        }
        else {
            panel_x = 0x280 - panel_width >> 1;
        }
    }
    panel_y = 0x32;
    if ((param_4 & 1) != 0) {
        panel_x = 0x10;
        panel_y = 0x20;
        panel_width = 0x260;
        panel_height = 0x1a0;
    }
    DAT_006f7374 = control_pictures;
    FUN_00407980();
    ui_mode = 10;
    if ((param_4 & 8) != 0) {
        panel_flags = panel_flags | 8;
    }
    else {
        FUN_00408280(1);
    }
}
