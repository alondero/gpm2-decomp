// MATCH: exact
// Oracle function at virtual address 0x004c47e0.

#include "event.h"
#include "track.h"

extern unsigned char event_index;
extern char DAT_005ca184[];
extern short engine_capacity;
extern short last_engine_capacity;
extern char DAT_0069cede[];
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_00719900[];
extern char DAT_00719904[];
extern char DAT_0071d30c[];
extern char research_line_names[];
extern int draw_text();
extern int draw_page_background();
extern int part_name();
extern int trim_name();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_fia_notice_page(void)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int format_6;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int text_9;
        int format_7;
        int format_8;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int text_16;
        int text_17;
        char local_f0[3];
        char local_ed[1];
        int local_ec;
        int amount;
        unsigned char i;
        char pad_1[3];
        char part[4];
        int local_dc;
        int y;
        int x;
        unsigned char local_d0;
        char pad_2[3];
        int local_cc;
        char trimmed[192];
        int x_2;
        int x_3;
    } _f;
#pragma pack(pop)

    _f.y = 0x4b;
    _f.x_3 = 0x3c;
    _f.x_2 = 0x55;
    _f.local_d0 = *(char *)(DAT_005ca184 + event_index * 0x2c);
    *(int *)_f.local_f0 = events[event_index].values[1];
    _f.local_dc = events[event_index].values[2];
    _f.amount = events[event_index].values[3];
    _f.local_cc = events[event_index].values[4];
    _f.local_ec = events[event_index].values[5];
    switch (_f.local_d0) {
    case 4:
        draw_page_background(0x2f);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b2f, (int)text_buffer, 0xff);
        _f.text_17 = (int)text_buffer;
        draw_text(_f.text_17, _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        _f.y += 0x10;
        LoadStringA(app_instance, 0x1b26, (int)text_buffer, 0xff);
        _f.text_16 = (int)text_buffer;
        draw_text(_f.text_16, _f.x_3, _f.y, 0);
        *(int *)_f.local_f0 = events[event_index].values[1];
        *(int *)_f.local_f0 = events[event_index].values[2];
        *(int *)_f.local_f0 = events[event_index].values[3];
        *(int *)_f.local_f0 = events[event_index].values[4];
        trim_name((int)(tracks[events[event_index].values[2]].name), (int)_f.trimmed);
        text_colour = 0xb;
        _f.y += 6;
        _f.y += 0x10;
        _f.x = draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
        if (events[event_index].values[4] != -2) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x22e0, (int)text_buffer, 0xff);
            _f.text_15 = (int)text_buffer;
            _f.x = draw_text(_f.text_15, _f.x, _f.y, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[4]].name), _f.x, _f.y, 0);
        }
        _f.y += 0x10;
        text_colour = 0xdc;
        _f.y += 0x10;
        LoadStringA(app_instance, 0x1b27, (int)text_buffer, 0xff);
        _f.text_14 = (int)text_buffer;
        draw_text(_f.text_14, _f.x_3, _f.y, 0);
        trim_name((int)(tracks[events[event_index].values[1]].name), (int)_f.trimmed);
        text_colour = 0xb;
        _f.y += 0x10;
        _f.x = draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
        if (events[event_index].values[3] != -2) {
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x22e0, (int)text_buffer, 0xff);
            _f.text_13 = (int)text_buffer;
            _f.x = draw_text(_f.text_13, _f.x, _f.y, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[3]].name), _f.x, _f.y, 0);
        }
        return;
    case 2:
        draw_page_background(0x2e);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b30, (int)text_buffer, 0xff);
        _f.text_12 = (int)text_buffer;
        draw_text(_f.text_12, _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        _f.y += 0x10;
        LoadStringA(app_instance, 0x1b28, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        draw_text(_f.text_11, _f.x_3, _f.y, 0);
        _f.y += 0x10;
        LoadStringA(app_instance, 0x1b2a, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        draw_text(_f.text_10, _f.x_3, _f.y, 0);
        if (_f.local_cc != 0 && _f.local_ec != 0 && _f.amount != 0) {
            LoadStringA(app_instance, 0x1b2e, (int)text_buffer, 0xff);
            _f.format_8 = (int)text_buffer;
            sprintf((int)_f.trimmed, _f.format_8, prefixed_money_text((int)DAT_00719900, _f.amount));
        }
        else {
            if (_f.local_ec != 0 && _f.amount != 0) {
                LoadStringA(app_instance, 0x1b2d, (int)text_buffer, 0xff);
                _f.format_7 = (int)text_buffer;
                sprintf((int)_f.trimmed, _f.format_7, prefixed_money_text((int)DAT_00719904, _f.amount));
            }
            else {
                if (_f.local_cc != 0) {
                    LoadStringA(app_instance, 0x1b2c, (int)text_buffer, 0xff);
                    _f.text_9 = (int)text_buffer;
                    strcpy((int)_f.trimmed, _f.text_9);
                }
                else {
                    LoadStringA(app_instance, 0x1b2b, (int)text_buffer, 0xff);
                    _f.text_8 = (int)text_buffer;
                    strcpy((int)_f.trimmed, _f.text_8);
                }
            }
        }
        _f.y += 0x10;
        draw_text((int)_f.trimmed, _f.x_3, _f.y, 0);
        return;
    case 1:
    case 3:
        draw_page_background(0x2f);
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b2f, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        draw_text(_f.text_7, _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        if (_f.local_d0 == 3) {
            _f.y += 0x10;
            LoadStringA(app_instance, 0x1b2f, (int)text_buffer, 0xff);
            _f.text_6 = (int)text_buffer;
            draw_text(_f.text_6, _f.x_3, _f.y, 0);
            _f.y += 0x10;
            LoadStringA(app_instance, 0x1b30, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            draw_text(_f.text_5, _f.x_3, _f.y, 0);
        }
        else {
            if (_f.local_d0 == 1) {
                _f.y += 0x10;
                LoadStringA(app_instance, 0x1b2f, (int)text_buffer, 0xff);
                _f.text_4 = (int)text_buffer;
                draw_text(_f.text_4, _f.x_3, _f.y, 0);
                _f.y += 0x10;
                LoadStringA(app_instance, 0x1b31, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                draw_text(_f.text_3, _f.x_3, _f.y, 0);
            }
        }
        _f.y += 6;
        text_colour = 0xb;
        if ((*(int *)_f.local_ed & 0x20) != 0) {
            if (last_engine_capacity > engine_capacity) {
                _f.y += 0x10;
                LoadStringA(app_instance, 0x1b32, (int)text_buffer, 0xff);
                _f.text_2 = (int)text_buffer;
                draw_text(_f.text_2, _f.x_2, _f.y, 0);
            }
            else {
                _f.y += 0x10;
                LoadStringA(app_instance, 0x1b33, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                draw_text(_f.text, _f.x_2, _f.y, 0);
            }
        }
        if ((*(int *)_f.local_ed & 0x10) != 0) {
            LoadStringA(app_instance, 0x1b34, (int)text_buffer, 0xff);
            _f.format_6 = (int)text_buffer;
            sprintf((int)_f.trimmed, _f.format_6, minimum_weight);
            _f.y += 0x10;
            draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
        }
        for (_f.i = 0; _f.i < 0x1c; _f.i++) {
            if ((*(int *)_f.local_f0 & 1 << (char)_f.i) != 0) {
                if (_f.i < 9) {
                    if ((banned_driver_aids & 1 << (char)_f.i) != 0) {
                        LoadStringA(app_instance, 0x1b35, (int)text_buffer, 0xff);
                        _f.format_5 = (int)text_buffer;
                        sprintf((int)_f.trimmed, _f.format_5, *(int *)(research_line_names + _f.i * 4));
                    }
                    else {
                        LoadStringA(app_instance, 0x1b36, (int)text_buffer, 0xff);
                        _f.format_4 = (int)text_buffer;
                        sprintf((int)_f.trimmed, _f.format_4, *(int *)(research_line_names + _f.i * 4));
                    }
                    _f.y += 0x10;
                    draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
                }
                else {
                    if (_f.i != 0x14 && _f.i != 0x19) {
                        if (*(char *)(DAT_0069cede + _f.i) == 0) {
                            LoadStringA(app_instance, 0x1b37, (int)text_buffer, 0xff);
                            _f.format_3 = (int)text_buffer;
                            sprintf((int)_f.trimmed, _f.format_3, *(int *)(DAT_0071d30c + _f.i * 4));
                        }
                        else {
                            if (*(char *)(DAT_0069cede + _f.i) == 0xf) {
                                LoadStringA(app_instance, 0x1b38, (int)text_buffer, 0xff);
                                _f.format_2 = (int)text_buffer;
                                sprintf((int)_f.trimmed, _f.format_2, *(int *)(DAT_0071d30c + _f.i * 4));
                            }
                            else {
                                LoadStringA(app_instance, 0x1b39, (int)text_buffer, 0xff);
                                _f.format = (int)text_buffer;
                                sprintf((int)_f.trimmed, _f.format, *(int *)(DAT_0071d30c + _f.i * 4), part_name(0, 0, _f.i - 9, *(char *)(DAT_0069cede + _f.i), (int)_f.part));
                            }
                        }
                        _f.y += 0x10;
                        draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
                    }
                }
            }
        }
        return;
    }
}
