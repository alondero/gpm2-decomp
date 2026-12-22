// MATCH: exact
// Oracle function at virtual address 0x004f3110.

#include "team.h"

extern int DAT_005b0220;
extern int page_choice_2;
extern char team_names[];
extern char DAT_006be750[];
extern char DAT_006bec10[];
extern char text_buffer[];
extern char text_colour;
extern char DAT_006dfa30[];
extern char DAT_006e8b10[];
extern int app_instance;
extern int draw_panel_text();
extern int draw_box();
extern int FUN_004f3660();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_supplier_offer_panel(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int format;
        int format_2;
        int format_3;
        int format_4;
        int team;
        int local_ac;
        int count;
        char text_4[152];
        int y;
        int x;
        int count_2;
    } _f;
#pragma pack(pop)

    _f.team = 0;
    _f.y = 0x32;
    _f.count_2 = 0;
    _f.x = 0x28;
    draw_box(0xd4, 0xa6, 0x125, 0x59, 3);
    text_colour = 0xdc;
    switch (DAT_005b0220) {
    case 1:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.format_4 = (int)text_buffer;
        sprintf((int)_f.text_4, _f.format_4, (int)(DAT_006bec10 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.team].tyre_supplier;
        break;
    case 2:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.text_4, _f.format_3, (int)(DAT_006e8b10 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.team].fuel_supplier;
        break;
    case 3:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_4, _f.format_2, (int)(DAT_006be750 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.team].parts_supplier;
        break;
    case 4:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_4, _f.format, (int)(DAT_006dfa30 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.team].security_adviser;
        break;
    }
    draw_panel_text((int)_f.text_4, 0xf, 0x1e, 0, 0xdc);
    text_colour = 0xb;
    _f.count = 0;
    for (; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            if (_f.count_2 == 3) {
                _f.count_2 = 0;
                _f.y += 0x14;
            }
            switch (DAT_005b0220) {
            case 1:
                _f.local_ac = teams[_f.team].tyre_supplier;
                break;
            case 2:
                _f.local_ac = teams[_f.team].fuel_supplier;
                break;
            case 3:
                _f.local_ac = teams[_f.team].parts_supplier;
                break;
            case 4:
                _f.local_ac = teams[_f.team].security_adviser;
                break;
            }
            if (_f.local_ac == page_choice_2) {
                draw_panel_text((int)(team_names + teams[_f.team].name * 0x14), _f.count_2 * 0x5a + _f.x, _f.y, 0, text_colour);
                _f.count_2++;
                _f.count++;
            }
        }
    }
    if (_f.count == 0) {
        LoadStringA(app_instance, 0x3b7d, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_panel_text(_f.text_3, _f.x, _f.y, 0, 0xb);
    }
    LoadStringA(app_instance, 0x270e, (int)text_buffer, 0xff);
    _f.text_2 = (int)text_buffer;
    draw_panel_text(_f.text_2, 0x12, 0x78, 0, 0xdc);
    LoadStringA(app_instance, 0x3aa6, (int)text_buffer, 0xff);
    _f.text = (int)text_buffer;
    draw_panel_text(_f.text, 0x12, 0x9b, 0, 0xdc);
    FUN_004f3660(0);
}
