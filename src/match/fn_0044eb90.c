// MATCH: exact
// Oracle function at virtual address 0x0044eb90.

extern char DAT_00651b80[];
extern char page_text[];
extern int DAT_00692f6c;
extern char DAT_00692f70[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f7c[];
extern char DAT_00692f80[];
extern char DAT_00692f84[];
extern char DAT_00692f8c[];
extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f98[];
extern char DAT_00692f9c[];
extern char DAT_00692fa0[];
extern char DAT_00692fa4[];
extern char DAT_00692fa8[];
extern char DAT_00692fac[];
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

void draw_control(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_14 = *(int *)(DAT_00692f74 + (param_1 << 6));
    _f.local_20 = *(int *)(DAT_00692f78 + (param_1 << 6));
    _f.local_1c = *(int *)(DAT_00692f98 + (param_1 << 6));
    _f.local_c = _f.local_14;
    _f.local_4 = 0;
    _f.local_8 = 0;
    if (param_1 == -1 || param_1 == 0x270f || ((*(int *)(DAT_00692fac + (param_1 << 6)) & 1) != 0 && (*(int *)(DAT_00692fac + (param_1 << 6)) & 2) == 0)) {
    }
    else {
        if (*(int *)(DAT_00692f70 + (param_1 << 6)) != 4 && *(int *)(DAT_00692f70 + (param_1 << 6)) != 9 && *(int *)(DAT_00692f70 + (param_1 << 6)) != 0xa) {
            _f.local_28 = *(int *)(DAT_00692f74 + (param_1 << 6));
            _f.local_2c = *(int *)(DAT_00692f78 + (param_1 << 6));
            _f.local_18 = *(int *)(DAT_00692f7c + (param_1 << 6)) - _f.local_28;
            _f.local_24 = *(int *)(DAT_00692f80 + (param_1 << 6)) - _f.local_2c;
            if ((param_2 & 0x40) != 0) {
                _f.local_10 = *(int *)(DAT_00692f90 + (param_1 << 6));
                _f.local_4 = 1;
                _f.local_8 = 1;
            }
            else {
                _f.local_10 = *(int *)(DAT_00692f94 + (param_1 << 6));
            }
            if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 8 || *(int *)(DAT_00692f70 + (param_1 << 6)) == 0x10 || *(int *)(DAT_00692f70 + (param_1 << 6)) == 0x20) {
                draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x14, 0x14, (int)DAT_006db300);
                if ((param_2 & 4) != 0) {
                    return;
                }
                show_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), 0x14, 0x14);
                return;
            }
            else {
                if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 0x11) {
                    draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x1e, 0x1c, (int)DAT_00651b80);
                    if ((param_2 & 4) != 0) {
                        return;
                    }
                    show_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), *(int *)(DAT_00692f7c + (param_1 << 6)), 0x1e);
                    return;
                }
                else {
                    if (*(int *)(DAT_00692f70 + (param_1 << 6)) == -0x8000) {
                        draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, *(int *)(DAT_00692f7c + (param_1 << 6)) - *(int *)(DAT_00692f74 + (param_1 << 6)), 0x14, icon_bar_pictures);
                        if ((param_2 & 4) != 0) {
                            return;
                        }
                        show_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), *(int *)(DAT_00692f7c + (param_1 << 6)), 0x14);
                        return;
                    }
                    else {
                        if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 2 && *(int *)(DAT_00692f98 + (param_1 << 6)) == -2) {
                            if ((*(int *)(DAT_00692fac + (param_1 << 6)) & 1) != 0) {
                                return;
                            }
                            draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x20, 0x20, (int)DAT_006dfb10);
                            if ((param_2 & 4) != 0) {
                                return;
                            }
                            refresh_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), *(int *)(DAT_00692fa8 + (param_1 << 6)), *(int *)(DAT_00692f80 + (param_1 << 6)) + 1);
                            return;
                        }
                        else {
                            if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 3) {
                                FUN_0046f3a0(param_1, *(int *)(DAT_00692f8c + (param_1 << 6)), (int)(page_text + param_1 * 0x32), *(int *)(DAT_00692f90 + (param_1 << 6)));
                                if ((param_2 & 4) != 0) {
                                    return;
                                }
                                refresh_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), *(int *)(DAT_00692fa8 + (param_1 << 6)), *(int *)(DAT_00692f80 + (param_1 << 6)) + 1);
                                return;
                            }
                            else {
                                if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 0xb) {
                                    FUN_0044ac50(param_1, 0);
                                    if (focused_control == param_1) {
                                        FUN_0044f3c0(param_1, param_2, 0);
                                    }
                                    if ((param_2 & 4) != 0) {
                                        return;
                                    }
                                    show_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), 0x3c, 0x2c);
                                    return;
                                }
                            }
                        }
                    }
                }
            }
            if (*(int *)(DAT_00692f84 + (param_1 << 6)) == 0) {
                draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x20, 0x20, (int)DAT_006dfb10);
                _f.local_10++;
                if (_f.local_1c > 0) {
                    for (_f.local_30 = 0; _f.local_1c > _f.local_30; _f.local_30++) {
                        _f.local_14 += 0x20;
                        draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x20, 0x20, (int)DAT_006dfb10);
                    }
                }
                _f.local_10++;
                _f.local_14 += 0x20;
                draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x20, 0x20, (int)DAT_006dfb10);
            }
            else {
                if (*(int *)(DAT_00692f9c + (param_1 << 6)) == 0x81) {
                    if (_f.local_10 >= 0) {
                        FUN_00409980(_f.local_10, _f.local_14, _f.local_20, 0x3c, 0x2c, DAT_00692f6c, 0xe);
                    }
                    else {
                        FUN_00409980(-_f.local_10 - 1, _f.local_14, _f.local_20, 0x3c, 0x2c, DAT_006f7378, 0xe);
                    }
                }
                else {
                    if (_f.local_10 >= 0) {
                        draw_shadowed_picture(_f.local_10, _f.local_14, _f.local_20, 0x3c, 0x2c, DAT_00692f6c);
                    }
                    else {
                        draw_shadowed_picture(-_f.local_10 - 1, _f.local_14, _f.local_20, 0x3c, 0x2c, DAT_006f7378);
                    }
                }
                if ((*(int *)(DAT_00692fac + (param_1 << 6)) & 2) != 0) {
                    draw_picture(0, _f.local_14 + 0xa, _f.local_20 + 4, 0x28, 0x24, (int)DAT_006b9560);
                }
                if (focused_control == param_1) {
                    _f.local_28 -= 5;
                    _f.local_2c -= 5;
                    _f.local_18 += 0xa;
                    _f.local_24 += 0xa;
                    FUN_0044f3c0(param_1, param_2, 0);
                }
            }
            text_colour = 0xb;
            if (*(int *)(DAT_00692f70 + (param_1 << 6)) == 2) {
                _f.local_c += 0x28;
                draw_text((int)(page_text + param_1 * 0x32), _f.local_c, _f.local_20 + 8, 0xb);
            }
            else {
                _f.local_c = *(int *)(DAT_00692f8c + (param_1 << 6)) + _f.local_4;
                draw_text((int)(page_text + param_1 * 0x32), _f.local_c, *(int *)(DAT_00692f78 + (param_1 << 6)) + _f.local_8 + 8, 0xb);
            }
            if (*(int *)(DAT_00692fa0 + (param_1 << 6)) != 0) {
                draw_line(*(int *)(DAT_00692fa4 + (param_1 << 6)) + _f.local_c - 1, *(int *)(DAT_00692f78 + (param_1 << 6)) + _f.local_8 + 0x13, *(int *)(DAT_00692fa0 + (param_1 << 6)) + *(int *)(DAT_00692fa4 + (param_1 << 6)) + _f.local_c - 1, *(int *)(DAT_00692f78 + (param_1 << 6)) + _f.local_8 + 0x13, 0xa);
                draw_line(*(int *)(DAT_00692fa4 + (param_1 << 6)) + _f.local_c, *(int *)(DAT_00692f78 + (param_1 << 6)) + _f.local_8 + 0x14, *(int *)(DAT_00692fa0 + (param_1 << 6)) + *(int *)(DAT_00692fa4 + (param_1 << 6)) + _f.local_c, *(int *)(DAT_00692f78 + (param_1 << 6)) + _f.local_8 + 0x14, 0xb);
            }
        }
        if ((param_2 & 4) != 0) {
        }
        else {
            refresh_area(*(int *)(DAT_00692f74 + (param_1 << 6)), *(int *)(DAT_00692f78 + (param_1 << 6)), *(int *)(DAT_00692fa8 + (param_1 << 6)), *(int *)(DAT_00692f80 + (param_1 << 6)) + 4);
        }
    }
}
