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
        int local_cc;
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        char local_a4[152];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_b0 = 0;
    _f.local_c = 0x32;
    _f.local_4 = 0;
    _f.local_8 = 0x28;
    draw_box(0xd4, 0xa6, 0x125, 0x59, 3);
    text_colour = 0xdc;
    switch (DAT_005b0220) {
    case 1:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.local_b4 = (int)text_buffer;
        sprintf((int)_f.local_a4, _f.local_b4, (int)(DAT_006bec10 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.local_b0].tyre_supplier;
        break;
    case 2:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.local_b8 = (int)text_buffer;
        sprintf((int)_f.local_a4, _f.local_b8, (int)(DAT_006e8b10 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.local_b0].fuel_supplier;
        break;
    case 3:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.local_bc = (int)text_buffer;
        sprintf((int)_f.local_a4, _f.local_bc, (int)(DAT_006be750 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.local_b0].parts_supplier;
        break;
    case 4:
        LoadStringA(app_instance, 0x22ec, (int)text_buffer, 0xff);
        _f.local_c0 = (int)text_buffer;
        sprintf((int)_f.local_a4, _f.local_c0, (int)(DAT_006dfa30 + page_choice_2 * 0x24));
        _f.local_ac = teams[_f.local_b0].security_adviser;
        break;
    }
    draw_panel_text((int)_f.local_a4, 0xf, 0x1e, 0, 0xdc);
    text_colour = 0xb;
    _f.local_a8 = 0;
    for (; _f.local_b0 < 0xd; _f.local_b0++) {
        if (teams[_f.local_b0].control != 2) {
            if (_f.local_4 == 3) {
                _f.local_4 = 0;
                _f.local_c += 0x14;
            }
            switch (DAT_005b0220) {
            case 1:
                _f.local_ac = teams[_f.local_b0].tyre_supplier;
                break;
            case 2:
                _f.local_ac = teams[_f.local_b0].fuel_supplier;
                break;
            case 3:
                _f.local_ac = teams[_f.local_b0].parts_supplier;
                break;
            case 4:
                _f.local_ac = teams[_f.local_b0].security_adviser;
                break;
            }
            if (_f.local_ac == page_choice_2) {
                draw_panel_text((int)(team_names + teams[_f.local_b0].name * 0x14), _f.local_4 * 0x5a + _f.local_8, _f.local_c, 0, text_colour);
                _f.local_4++;
                _f.local_a8++;
            }
        }
    }
    if (_f.local_a8 == 0) {
        LoadStringA(app_instance, 0x3b7d, (int)text_buffer, 0xff);
        _f.local_c4 = (int)text_buffer;
        draw_panel_text(_f.local_c4, _f.local_8, _f.local_c, 0, 0xb);
    }
    LoadStringA(app_instance, 0x270e, (int)text_buffer, 0xff);
    _f.local_c8 = (int)text_buffer;
    draw_panel_text(_f.local_c8, 0x12, 0x78, 0, 0xdc);
    LoadStringA(app_instance, 0x3aa6, (int)text_buffer, 0xff);
    _f.local_cc = (int)text_buffer;
    draw_panel_text(_f.local_cc, 0x12, 0x9b, 0, 0xdc);
    FUN_004f3660(0);
}
