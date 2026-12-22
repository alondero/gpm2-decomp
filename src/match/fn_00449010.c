// MATCH: exact
// Oracle function at virtual address 0x00449010.

#include "control.h"

extern unsigned int page_flags;
extern unsigned char DAT_00692f9c;
extern int page_event;
extern unsigned char DAT_0069c8b0;
extern int (*DAT_0069c8bc)(char, char);
extern unsigned char DAT_0069c8cd;
extern unsigned char DAT_0069c93e;
extern unsigned short DAT_0069c944;
extern unsigned short DAT_0069c946;
extern unsigned char drop_down_menu;
extern unsigned char panel_pictures;
extern unsigned char DAT_006e574c;
extern char ui_mode;
extern unsigned int panel_flags;
extern int panel_control;
extern unsigned int panel_event;
extern unsigned char DAT_00716850;
extern int active_control;
int close_panel(int flags);
int panel_control_under_mouse(void);
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);
int draw_drop_down_panel(void);
int show_area(int x, int y, int width, int height);

void drop_down_panel_action(void)
{
    int local_8;
    int bVar1;
    unsigned int local_1;
    int bVar2;
    unsigned int local_18;
    int bVar3;
    int bVar4;

    if (ui_mode == '\n') {
        bVar1 = panel_event == 1;
    }
    else if (page_event == 1) {
        bVar1 = 1;
    }
    else {
        bVar1 = 0;
    }
    if (bVar1) {
        panel_control = panel_control_under_mouse();
        if (panel_control < (int)(unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)drop_down_menu * 2)) {
            if (ui_mode == '\n') {
                DAT_0069c93e = (&DAT_006e574c)[panel_control * 0x40];
            }
            else {
                DAT_0069c93e = (&DAT_00692f9c)[active_control * 0x40];
            }
            if (ui_mode == '\n') {
                bVar2 = panel_event == 5;
            }
            else if (page_event == 5) {
                bVar2 = 1;
            }
            else {
                bVar2 = 0;
            }
            if (bVar2) {
                DAT_0069c8b0 = 1;
            }
        }
        else {
            DAT_0069c93e = 0xff;
            if (DAT_0069c8b0 != 0) {
                local_8 = 1;
            }
        }
    }
    else {
        if (ui_mode == '\n') {
            bVar3 = panel_event == 3;
        }
        else if (page_event == 3) {
            bVar3 = 1;
        }
        else {
            bVar3 = 0;
        }
        if (bVar3) {
            DAT_0069c93e = 0xff;
        }
    }
    if (ui_mode == '\n') {
        local_18 = panel_flags & 4;
    }
    else {
        local_18 = page_flags & 4;
    }
    if (local_18 != 0) {
        DAT_0069c8b0 = 1;
    }
    if (ui_mode == '\n') {
        bVar4 = panel_event == 4;
    }
    else if (page_event == 4) {
        bVar4 = 1;
    }
    else {
        bVar4 = 0;
    }
    if ((bVar4) && (DAT_0069c8b0 != 0)) {
        local_8 = 1;
    }
    draw_drop_down_panel();
    show_area(DAT_0069c944, DAT_0069c946, panel_controls[0].right - (unsigned int)DAT_0069c944,
        (unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)drop_down_menu * 2) << 4);
    if (ui_mode == '\n') {
        local_1 = panel_flags & 4;
    }
    else {
        local_1 = page_flags & 4;
    }
    if ((local_1 == 0) && (local_8 == 1)) {
        close_panel(0);
        if (DAT_0069c8cd != 0) {
            draw_shadowed_picture(0x16, DAT_0069c944, DAT_0069c946 - 0x1c, 0x20, 0x20, &panel_pictures);
            show_area(DAT_0069c944, DAT_0069c946 - 0x1c, 0x20, 0x20);
        }
        (*DAT_0069c8bc)(DAT_0069c93e, drop_down_menu);
    }
}
