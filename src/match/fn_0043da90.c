// MATCH: exact
// Oracle function at virtual address 0x0043da90.

#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern char text_buffer[];
extern int panel_x;
extern int graphics_buffer;
extern int app_instance;
extern int draw_panel_text();
extern int draw_picture();
extern int draw_panel_title();
extern int FUN_0043dc10();
extern int frame_controls();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_team_logo_panel(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_14 = 0;
    _f.local_18 = -1;
    _f.local_8 = panel_x + 0x19;
    _f.local_4 = panel_y + 0x37;
    draw_panel_title(0);
    frame_controls(2, 6, 1);
    LoadStringA(app_instance, 0x118b, (int)text_buffer, 0xff);
    _f.local_1c = (int)text_buffer;
    draw_panel_text(_f.local_1c, 0x14, 0x23, 0, 0xdc);
    for (; _f.local_14 < 5; _f.local_14++) {
        for (_f.local_10 = 0; _f.local_10 < 8; _f.local_10++) {
            _f.local_18++;
            draw_picture(_f.local_18, _f.local_10 * 0x26 + _f.local_8, _f.local_14 * 0x26 + _f.local_4, 0x20, 0x20, graphics_buffer);
        }
    }
    _f.local_c = teams[page_choice_1].logo;
    _f.local_10 = _f.local_c % 8 * 0x26 + _f.local_8;
    _f.local_14 = _f.local_c / 8 * 0x26 + _f.local_4;
    FUN_0043dc10(_f.local_10 - 2, _f.local_14 - 2, 0x24, 0x24, 0xb);
}
