// MATCH: exact
// Oracle function at virtual address 0x0044eb90.

#include "control.h"

extern char DAT_00651b80[];
extern char page_text[];
extern int DAT_00692f6c;
extern int focused_control;
extern char DAT_006b9560[];
extern char DAT_006db300[];
extern char text_colour;
extern char DAT_006dfb10[];
extern int icon_bar_pictures;
extern int DAT_006f7378;
extern int draw_text();
extern int draw_line();
extern int draw_picture();
extern int draw_shadowed_picture();
extern int FUN_00409980();
extern int FUN_0044ac50();
extern int refresh_area();
extern int show_area();
extern int FUN_0044f3c0();
extern int FUN_0046f3a0();

void draw_control(int control, int flags)
{
#pragma pack(push, 1)
    struct {
        int i;
        int top;
        int left;
        int local_24;
        int y;
        int tiles;
        int local_18;
        int x;
        int picture;
        int x_2;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x = page_controls[control].left;
    _f.y = page_controls[control].top;
    _f.tiles = page_controls[control].tiles;
    _f.x_2 = _f.x;
    _f.local_4 = 0;
    _f.local_8 = 0;
    if (control == -1 || control == 0x270f || ((page_controls[control].flags & 1) != 0 && (page_controls[control].flags & 2) == 0)) {
    }
    else {
        if (page_controls[control].type != 4 && page_controls[control].type != 9 && page_controls[control].type != 0xa) {
            _f.left = page_controls[control].left;
            _f.top = page_controls[control].top;
            _f.local_18 = page_controls[control].right - _f.left;
            _f.local_24 = page_controls[control].bottom - _f.top;
            if ((flags & 0x40) != 0) {
                _f.picture = page_controls[control].pressed_picture;
                _f.local_4 = 1;
                _f.local_8 = 1;
            }
            else {
                _f.picture = page_controls[control].picture;
            }
            if (page_controls[control].type == 8 || page_controls[control].type == 0x10 || page_controls[control].type == 0x20) {
                draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x14, 0x14, (int)DAT_006db300);
                if ((flags & 4) != 0) {
                    return;
                }
                show_area(page_controls[control].left, page_controls[control].top, 0x14, 0x14);
                return;
            }
            else {
                if (page_controls[control].type == 0x11) {
                    draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x1e, 0x1c, (int)DAT_00651b80);
                    if ((flags & 4) != 0) {
                        return;
                    }
                    show_area(page_controls[control].left, page_controls[control].top, page_controls[control].right, 0x1e);
                    return;
                }
                else {
                    if (page_controls[control].type == -0x8000) {
                        draw_shadowed_picture(_f.picture, _f.x, _f.y, page_controls[control].right - page_controls[control].left, 0x14, icon_bar_pictures);
                        if ((flags & 4) != 0) {
                            return;
                        }
                        show_area(page_controls[control].left, page_controls[control].top, page_controls[control].right, 0x14);
                        return;
                    }
                    else {
                        if (page_controls[control].type == 2 && page_controls[control].tiles == -2) {
                            if ((page_controls[control].flags & 1) != 0) {
                                return;
                            }
                            draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x20, 0x20, (int)DAT_006dfb10);
                            if ((flags & 4) != 0) {
                                return;
                            }
                            refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].field_38, page_controls[control].bottom + 1);
                            return;
                        }
                        else {
                            if (page_controls[control].type == 3) {
                                FUN_0046f3a0(control, page_controls[control].text_x, (int)(page_text + control * 0x32), page_controls[control].pressed_picture);
                                if ((flags & 4) != 0) {
                                    return;
                                }
                                refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].field_38, page_controls[control].bottom + 1);
                                return;
                            }
                            else {
                                if (page_controls[control].type == 0xb) {
                                    FUN_0044ac50(control, 0);
                                    if (focused_control == control) {
                                        FUN_0044f3c0(control, flags, 0);
                                    }
                                    if ((flags & 4) != 0) {
                                        return;
                                    }
                                    show_area(page_controls[control].left, page_controls[control].top, 0x3c, 0x2c);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            if (page_controls[control].field_14 == 0) {
                draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x20, 0x20, (int)DAT_006dfb10);
                _f.picture++;
                if (_f.tiles > 0) {
                    for (_f.i = 0; _f.tiles > _f.i; _f.i++) {
                        _f.x += 0x20;
                        draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x20, 0x20, (int)DAT_006dfb10);
                    }
                }
                _f.picture++;
                _f.x += 0x20;
                draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x20, 0x20, (int)DAT_006dfb10);
            }
            else {
                if (page_controls[control].value == 0x81) {
                    if (_f.picture >= 0) {
                        FUN_00409980(_f.picture, _f.x, _f.y, 0x3c, 0x2c, DAT_00692f6c, 0xe);
                    }
                    else {
                        FUN_00409980(-_f.picture - 1, _f.x, _f.y, 0x3c, 0x2c, DAT_006f7378, 0xe);
                    }
                }
                else {
                    if (_f.picture >= 0) {
                        draw_shadowed_picture(_f.picture, _f.x, _f.y, 0x3c, 0x2c, DAT_00692f6c);
                    }
                    else {
                        draw_shadowed_picture(-_f.picture - 1, _f.x, _f.y, 0x3c, 0x2c, DAT_006f7378);
                    }
                }
                if ((page_controls[control].flags & 2) != 0) {
                    draw_picture(0, _f.x + 0xa, _f.y + 4, 0x28, 0x24, (int)DAT_006b9560);
                }
                if (focused_control == control) {
                    _f.left -= 5;
                    _f.top -= 5;
                    _f.local_18 += 0xa;
                    _f.local_24 += 0xa;
                    FUN_0044f3c0(control, flags, 0);
                }
            }
            text_colour = 0xb;
            if (page_controls[control].type == 2) {
                _f.x_2 += 0x28;
                draw_text((int)(page_text + control * 0x32), _f.x_2, _f.y + 8, 0xb);
            }
            else {
                _f.x_2 = page_controls[control].text_x + _f.local_4;
                draw_text((int)(page_text + control * 0x32), _f.x_2, page_controls[control].top + _f.local_8 + 8, 0xb);
            }
            if (page_controls[control].field_30 != 0) {
                draw_line(page_controls[control].field_34 + _f.x_2 - 1, page_controls[control].top + _f.local_8 + 0x13, page_controls[control].field_30 + page_controls[control].field_34 + _f.x_2 - 1, page_controls[control].top + _f.local_8 + 0x13, 0xa);
                draw_line(page_controls[control].field_34 + _f.x_2, page_controls[control].top + _f.local_8 + 0x14, page_controls[control].field_30 + page_controls[control].field_34 + _f.x_2, page_controls[control].top + _f.local_8 + 0x14, 0xb);
            }
        }
        if ((flags & 4) != 0) {
        }
        else {
            refresh_area(page_controls[control].left, page_controls[control].top, page_controls[control].field_38, page_controls[control].bottom + 4);
        }
    }
}
