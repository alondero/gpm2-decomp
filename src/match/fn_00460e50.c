// MATCH: exact
// Oracle function at virtual address 0x00460e50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_build_facility_panel(void)
{
    struct {
        int jj;
        int mm;
        int local_14;
        int local_10;
        UINT local_c;
        unsigned int local_8;
    } f;

    f.local_10 = 0;
    f.local_14 = 0x32;
    f.local_c = 0x1cca;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1cd6, &text_buffer, 0xff);
    f.mm = (int)&text_buffer;
    draw_panel_text(f.mm, 0x14, 0x1e, 0, 0xdc);
    for (; f.local_10 < 6; f.local_10 = f.local_10 + 1) {
        if (teams[player_team].facility_state[f.local_10] == 0) {
            if (f.local_10 == page_choice_1) {
                f.local_8 = 0xdc;
            }
            else {
                f.local_8 = 0xb;
            }
            LoadStringA(app_instance, f.local_c, &text_buffer, 0xff);
            f.jj = (int)&text_buffer;
            draw_panel_text(f.jj, 0x14, f.local_14, 0, f.local_8);
            f.local_14 = f.local_14 + 0x12;
        }
        f.local_c = f.local_c + 1;
    }
    if (f.local_14 == 0x32) {
        page_choice_2 = 1;
    }
}
