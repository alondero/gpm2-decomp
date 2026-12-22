// MATCH: exact
// Oracle function at virtual address 0x004823f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_00651108;
extern unsigned char DAT_00651b80;
extern unsigned int DAT_0066d1a8;
extern short race_view_on;
extern unsigned short race_flags;
extern unsigned char DAT_00692fac[];
int draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int find_control(int param_1);
int window_is_open(int param_1);

void draw_race_buttons(unsigned int param_1, int param_2)
{
    struct frame {
        int sprite;
        int index;
    } f;

    if ((short)race_view_on == 0) {
        return;
        goto LAB_0048242e;
    }
    if (DAT_00651108 != 0) {
        DAT_0066d1a8 = 1;
        return;
    }
LAB_0048242e:
    f.index = find_control(0xb);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xd;
        if (window_is_open(3) != 0) {
            f.sprite = f.sprite - 1;
        }
        draw_shadowed_picture(f.sprite, page_controls[f.index].left,
            page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            show_area(page_controls[f.index].left,
                page_controls[f.index].top, 0x1e, 0x1c);
        }
    }
NEXT0:
    f.index = find_control(10);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xb;
        if (window_is_open(5) != 0) {
            f.sprite = f.sprite - 1;
        }
        draw_shadowed_picture(f.sprite, page_controls[f.index].left,
            page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            show_area(page_controls[f.index].left,
                page_controls[f.index].top, 0x1e, 0x1c);
        }
    }
NEXT1:
    f.index = find_control(0xc);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0xf;
        if (window_is_open(6) != 0) {
            f.sprite = f.sprite - 1;
        }
        draw_shadowed_picture(f.sprite, page_controls[f.index].left,
            page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            show_area(page_controls[f.index].left,
                page_controls[f.index].top, 0x1e, 0x1c);
        }
    }
NEXT2:
    f.index = find_control(0x1b);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0x2f;
        if (window_is_open(1) != 0) {
            f.sprite = f.sprite - 1;
        }
        draw_shadowed_picture(f.sprite, page_controls[f.index].left,
            page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            show_area(page_controls[f.index].left,
                page_controls[f.index].top, 0x1e, 0x1c);
        }
    }
NEXT3:
    f.index = find_control(0x10);
    if ((f.index != -1) && (((DAT_00692fac[f.index * 0x40] & 1) == 1) == 0)) {
        f.sprite = 0x11;
        if ((race_flags & 0x10) != 0) {
            f.sprite = f.sprite - 1;
        }
        draw_shadowed_picture(f.sprite, page_controls[f.index].left,
            page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
        if (param_2 != 0) {
            show_area(page_controls[f.index].left,
                page_controls[f.index].top, 0x1e, 0x1c);
        }
    }
NEXT4:
    f.index = find_control(0x1d);
    if (!((network_mode == 0) || (network_player == 0))) {
    }
    else {
        if (f.index != -1) {
            if ((race_flags & 0x100) != 0) {
                draw_shadowed_picture(0x25, page_controls[f.index].left,
                    page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
            }
            else {
                draw_shadowed_picture(0x24, page_controls[f.index].left,
                    page_controls[f.index].top, 0x1e, 0x1c, &DAT_00651b80);
            }
            if (param_2 != 0) {
                show_area(page_controls[f.index].left,
                    page_controls[f.index].top, 0x1e, 0x1c);
            }
        }
    }
LAB_0048283b:
    ;
}
