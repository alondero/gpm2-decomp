// MATCH: exact
// Oracle function at virtual address 0x004d3660.

extern int DAT_00690a00;
extern int DAT_006973c0;
extern char ui_mode;
extern int DAT_00713cf0;
extern int panel_flags;
extern int DAT_00715094;
extern int DAT_00719a1c;
extern int draw_picture();
extern int FUN_0040b0a0();
extern int show_area();

void FUN_004d3660(int param_1)
{
    if ((ui_mode == 0xa ? panel_flags & 1 : DAT_00690a00 & 1) && param_1 == 1) {
        DAT_00719a1c = 1;
    }
    if (DAT_00719a1c != 0) {
        if (param_1 == 1 && (ui_mode == 0xa ? panel_flags & 4 : DAT_00690a00 & 4) && ((ui_mode == 0xa ? DAT_00715094 == 1 : DAT_006973c0 == 1) || (ui_mode == 0xa ? DAT_00715094 == 2 : DAT_006973c0 == 2) || (ui_mode == 0xa ? panel_flags & 1 : DAT_00690a00 & 1))) {
            draw_picture(1, 0x209, 0x181, 0x2a, 0x26, DAT_00713cf0);
        }
        else {
            draw_picture(0, 0x209, 0x181, 0x2a, 0x26, DAT_00713cf0);
        }
        show_area(0x209, 0x181, 0x2a, 0x26);
        if (!(ui_mode == 0xa ? panel_flags & 4 : DAT_00690a00 & 4)) {
            DAT_00719a1c = 0;
            if (param_1 == 1) {
                FUN_0040b0a0();
            }
        }
    }
}
