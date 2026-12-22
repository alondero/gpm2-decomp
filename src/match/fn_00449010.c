// MATCH: exact
// Oracle function at virtual address 0x00449010.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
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
extern unsigned char DAT_0069c990;
extern unsigned char DAT_006dfb10;
extern unsigned char DAT_006e574c;
extern char ui_mode;
extern unsigned int panel_flags;
extern int panel_control;
extern unsigned int panel_event;
extern unsigned char DAT_00716850;
extern int active_control;
int close_panel(int param_1);
int FUN_004074b0(void);
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int draw_drop_down_panel(void);
int show_area(int a1, int a2, int a3, int a4);

void drop_down_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        unsigned int local_20;
        int bVar4;
        unsigned int local_18;
        int bVar3;
        int bVar2;
        int bVar1;
        int local_8;
    } _f;
#pragma pack(pop)

    if (ui_mode == '\n') {
        _f.bVar1 = panel_event == 1;
    }
    else if (page_event == 1) {
        _f.bVar1 = 1;
    }
    else {
        _f.bVar1 = 0;
    }
    if (_f.bVar1) {
        panel_control = FUN_004074b0();
        if (panel_control < (int)(unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)DAT_0069c990 * 2)) {
            if (ui_mode == '\n') {
                DAT_0069c93e = (&DAT_006e574c)[panel_control * 0x40];
            }
            else {
                DAT_0069c93e = (&DAT_00692f9c)[active_control * 0x40];
            }
            if (ui_mode == '\n') {
                _f.bVar2 = panel_event == 5;
            }
            else if (page_event == 5) {
                _f.bVar2 = 1;
            }
            else {
                _f.bVar2 = 0;
            }
            if (_f.bVar2) {
                DAT_0069c8b0 = 1;
            }
        }
        else {
            DAT_0069c93e = 0xff;
            if (DAT_0069c8b0 != 0) {
                _f.local_8 = 1;
            }
        }
    }
    else {
        if (ui_mode == '\n') {
            _f.bVar3 = panel_event == 3;
        }
        else if (page_event == 3) {
            _f.bVar3 = 1;
        }
        else {
            _f.bVar3 = 0;
        }
        if (_f.bVar3) {
            DAT_0069c93e = 0xff;
        }
    }
    if (ui_mode == '\n') {
        _f.local_18 = panel_flags & 4;
    }
    else {
        _f.local_18 = page_flags & 4;
    }
    if (_f.local_18 != 0) {
        DAT_0069c8b0 = 1;
    }
    if (ui_mode == '\n') {
        _f.bVar4 = panel_event == 4;
    }
    else if (page_event == 4) {
        _f.bVar4 = 1;
    }
    else {
        _f.bVar4 = 0;
    }
    if ((_f.bVar4) && (DAT_0069c8b0 != 0)) {
        _f.local_8 = 1;
    }
    draw_drop_down_panel();
    show_area(DAT_0069c944, DAT_0069c946, panel_controls[0].right - (unsigned int)DAT_0069c944,
        (unsigned int)*(unsigned short *)(&DAT_00716850 + (unsigned int)DAT_0069c990 * 2) << 4);
    if (ui_mode == '\n') {
        _f.local_20 = panel_flags & 4;
    }
    else {
        _f.local_20 = page_flags & 4;
    }
    if ((_f.local_20 == 0) && (_f.local_8 == 1)) {
        close_panel(0);
        if (DAT_0069c8cd != 0) {
            draw_shadowed_picture(0x16, DAT_0069c944, DAT_0069c946 - 0x1c, 0x20, 0x20, &DAT_006dfb10);
            show_area(DAT_0069c944, DAT_0069c946 - 0x1c, 0x20, 0x20);
        }
        (*DAT_0069c8bc)(DAT_0069c93e, DAT_0069c990);
    }
}
