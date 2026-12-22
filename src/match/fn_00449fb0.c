// MATCH: exact
// Oracle function at virtual address 0x00449fb0.

extern int common_button_pictures;
extern int panel_y;
extern int control_pictures;
extern int panel_x;
extern int DAT_006f7374;
extern char DAT_00717420[];
extern char DAT_00717424[];
extern char DAT_00717428[];
extern char DAT_0071742c[];
extern char DAT_00717430[];
extern char DAT_00717434[];
extern char DAT_00717438[];
extern char DAT_0071743c[];
extern int add_panel_control();

void add_customise_buttons(int buttons)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = panel_x;
    _f.local_8 = panel_y;
    panel_x = 0;
    panel_y = 0;
    control_pictures = common_button_pictures;
    DAT_006f7374 = control_pictures;
    if ((buttons & 1) != 0 || (buttons & 4) != 0) {
        add_panel_control(0, (int)DAT_00717420, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    }
    if ((buttons & 2) != 0) {
        add_panel_control(0, (int)DAT_00717424, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        add_panel_control(0, (int)DAT_00717428, 0x1f4, 0x199, 2, 0x401b, 1, 9, 0);
    }
    else {
        if ((buttons & 4) != 0) {
            add_panel_control(0, (int)DAT_0071742c, 0, 0, 2, 0x4025, 1, 0xd, 0);
            add_panel_control(0, (int)DAT_00717430, 0, 0, 2, 0x4027, 1, 0xf, 0);
        }
        else {
            if ((buttons & 8) != 0) {
                add_panel_control(0, (int)DAT_00717434, 0, 0, 2, 0x400d, 1, 5, 0);
            }
            else {
                if ((buttons & 0x10) != 0) {
                    add_panel_control(0, (int)DAT_00717438, 0, 0, 2, 0x400d, 1, 5, 0);
                    add_panel_control(0, (int)DAT_0071743c, 0, 0, 2, 0x401b, 1, 9, 0);
                }
            }
        }
    }
    panel_x = _f.local_4;
    panel_y = _f.local_8;
}
