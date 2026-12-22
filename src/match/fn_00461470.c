// MATCH: exact
// Oracle function at virtual address 0x00461470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int page_choice_1[];
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned short player_team;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_sell_facility_panel(void)
{
    struct {
        int cache_inner;
        int cache_outer;
        int y;
        int index;
        int string_id;
        int colour;
    } f;

    f.index = 0;
    f.y = 0x32;
    f.string_id = 0x1cca;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1cdc, &text_buffer, 0xff);
    f.cache_outer = (int)&text_buffer;
    draw_panel_text(f.cache_outer, 0x14, 0x1e, 0, 0xdc);
    for (; f.index < 6; f.index = f.index + 1) {
        if (teams[(int)(short)player_team].facility_state[f.index] == 2) {
            if (f.index == (int)(page_choice_1[0] + 0)) {
                f.colour = 0xdc;
            }
            else {
                f.colour = 0xb;
            }
            LoadStringA(app_instance, f.string_id, &text_buffer, 0xff);
            f.cache_inner = (int)&text_buffer;
            draw_panel_text(f.cache_inner, 0x14, f.y, 0, f.colour);
            f.y = f.y + 0x12;
        }
        f.string_id = f.string_id + 1;
    }
    if (f.y == 0x32) {
        page_choice_2 = 1;
    }
}
