// MATCH: exact
// Oracle function at virtual address 0x00409cf0.

extern unsigned char DAT_00692fac;
extern unsigned char DAT_006dc700;
extern unsigned char menu_mode;
extern char ui_mode;
extern char DAT_00715074;
extern int menu_line_shown;
extern int DAT_00715408;
unsigned int FUN_00409c50(void);
int FUN_0040a8e0(void);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int hide_control_label(void);

void FUN_00409cf0(char param_1)
{
    if (!(((ui_mode == 11) || (ui_mode == 2)) && ((DAT_00692fac & 1) != 1))) {
    }
    else {
        DAT_006dc700 = 0;
        hide_control_label();
        if (param_1 == 0) {
            DAT_00715074 = FUN_00409c50();
        }
        else {
            DAT_00715074 = param_1;
        }
        if (DAT_00715074 == 0) {
        }
        else {
            menu_line_shown = 9999;
            DAT_00715408 = 9999;
            if (ui_mode != 2) {
                menu_mode = ui_mode;
            }
            ui_mode = 2;
            FUN_0040a8e0();
            refresh_area(0, 0x14, 0x280, 0xdc);
        }
    }
}
