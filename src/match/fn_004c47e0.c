// MATCH: exact
// Oracle function at virtual address 0x004c47e0.

#include "text.h"
#include "rules.h"
#include "event.h"
#include "track.h"

extern unsigned char event_index;
extern char DAT_0069ced4[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char component_names[];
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
    _f.local_d0 = events[event_index].values[0];
    *(int *)_f.local_f0 = events[event_index].values[1];
    _f.local_dc = events[event_index].values[2];
    _f.amount = events[event_index].values[3];
    _f.local_cc = events[event_index].values[4];
    _f.local_ec = events[event_index].values[5];
    switch (_f.local_d0) {
    case 4:
        draw_page_background(0x2f);
        text_colour = 0xb;
        draw_text(load_text(0x3b2f), _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        _f.y += 0x10;
        draw_text(load_text(0x1b26), _f.x_3, _f.y, 0);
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
            _f.x = draw_text(load_text(0x22e0), _f.x, _f.y, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[4]].name), _f.x, _f.y, 0);
        }
        _f.y += 0x10;
        text_colour = 0xdc;
        _f.y += 0x10;
        draw_text(load_text(0x1b27), _f.x_3, _f.y, 0);
        trim_name((int)(tracks[events[event_index].values[1]].name), (int)_f.trimmed);
        text_colour = 0xb;
        _f.y += 0x10;
        _f.x = draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
        if (events[event_index].values[3] != -2) {
            text_colour = 0xdc;
            _f.x = draw_text(load_text(0x22e0), _f.x, _f.y, 0);
            text_colour = 0xb;
            draw_text((int)(tracks[events[event_index].values[3]].name), _f.x, _f.y, 0);
        }
        return;
    case 2:
        draw_page_background(0x2e);
        text_colour = 0xb;
        draw_text(load_text(0x3b30), _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        _f.y += 0x10;
        draw_text(load_text(0x1b28), _f.x_3, _f.y, 0);
        _f.y += 0x10;
        draw_text(load_text(0x1b2a), _f.x_3, _f.y, 0);
        if (_f.local_cc != 0 && _f.local_ec != 0 && _f.amount != 0) {
            sprintf((int)_f.trimmed, load_text(0x1b2e), prefixed_money_text("", _f.amount));
        }
        else {
            if (_f.local_ec != 0 && _f.amount != 0) {
                sprintf((int)_f.trimmed, load_text(0x1b2d), prefixed_money_text("", _f.amount));
            }
            else {
                if (_f.local_cc != 0) {
                    strcpy((int)_f.trimmed, load_text(0x1b2c));
                }
                else {
                    strcpy((int)_f.trimmed, load_text(0x1b2b));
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
        draw_text(load_text(0x3b2f), _f.x_3, 0x28, 4);
        text_colour = 0xdc;
        if (_f.local_d0 == 3) {
            _f.y += 0x10;
            draw_text(load_text(0x1b2f), _f.x_3, _f.y, 0);
            _f.y += 0x10;
            draw_text(load_text(0x1b30), _f.x_3, _f.y, 0);
        }
        else {
            if (_f.local_d0 == 1) {
                _f.y += 0x10;
                draw_text(load_text(0x1b2f), _f.x_3, _f.y, 0);
                _f.y += 0x10;
                draw_text(load_text(0x1b31), _f.x_3, _f.y, 0);
            }
        }
        _f.y += 6;
        text_colour = 0xb;
        if ((*(int *)_f.local_ed & 0x20) != 0) {
            if (rules.last_engine_capacity > rules.engine_capacity) {
                _f.y += 0x10;
                draw_text(load_text(0x1b32), _f.x_2, _f.y, 0);
            }
            else {
                _f.y += 0x10;
                draw_text(load_text(0x1b33), _f.x_2, _f.y, 0);
            }
        }
        if ((*(int *)_f.local_ed & 0x10) != 0) {
            sprintf((int)_f.trimmed, load_text(0x1b34), rules.minimum_weight);
            _f.y += 0x10;
            draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
        }
        for (_f.i = 0; _f.i < 0x1c; _f.i++) {
            if ((*(int *)_f.local_f0 & 1 << (char)_f.i) != 0) {
                if (_f.i < 9) {
                    if ((rules.banned_driver_aids & 1 << (char)_f.i) != 0) {
                        sprintf((int)_f.trimmed, load_text(0x1b35), *(int *)(research_line_names + _f.i * 4));
                    }
                    else {
                        sprintf((int)_f.trimmed, load_text(0x1b36), *(int *)(research_line_names + _f.i * 4));
                    }
                    _f.y += 0x10;
                    draw_text((int)_f.trimmed, _f.x_2, _f.y, 0);
                }
                else {
                    if (_f.i != 0x14 && _f.i != 0x19) {
                        if (*(char *)((DAT_0069ced4 + 10) + _f.i) == 0) {
                            sprintf((int)_f.trimmed, load_text(0x1b37), ((int *)component_names)[_f.i - 9]);
                        }
                        else {
                            if (*(char *)((DAT_0069ced4 + 10) + _f.i) == 0xf) {
                                sprintf((int)_f.trimmed, load_text(0x1b38), ((int *)component_names)[_f.i - 9]);
                            }
                            else {
                                sprintf((int)_f.trimmed, load_text(0x1b39), ((int *)component_names)[_f.i - 9], part_name(0, 0, _f.i - 9, *(char *)((DAT_0069ced4 + 10) + _f.i), (int)_f.part));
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
