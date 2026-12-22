// MATCH: exact
// Oracle function at virtual address 0x004d3660.

extern int page_flags;
extern int page_event;
extern char ui_mode;
extern int scratch_buffer;
extern int panel_flags;
extern int panel_event;
extern int DAT_00719a1c;
extern int draw_picture();
extern int show_main_page();
extern int show_area();

void FUN_004d3660(int param_1)
{
    if ((ui_mode == 0xa ? panel_flags & 1 : page_flags & 1) && param_1 == 1) {
        DAT_00719a1c = 1;
    }
    if (DAT_00719a1c != 0) {
        if (param_1 == 1 && (ui_mode == 0xa ? panel_flags & 4 : page_flags & 4) && ((ui_mode == 0xa ? panel_event == 1 : page_event == 1) || (ui_mode == 0xa ? panel_event == 2 : page_event == 2) || (ui_mode == 0xa ? panel_flags & 1 : page_flags & 1))) {
            draw_picture(1, 0x209, 0x181, 0x2a, 0x26, scratch_buffer);
        }
        else {
            draw_picture(0, 0x209, 0x181, 0x2a, 0x26, scratch_buffer);
        }
        show_area(0x209, 0x181, 0x2a, 0x26);
        if (!(ui_mode == 0xa ? panel_flags & 4 : page_flags & 4)) {
            DAT_00719a1c = 0;
            if (param_1 == 1) {
                show_main_page();
            }
        }
    }
}
