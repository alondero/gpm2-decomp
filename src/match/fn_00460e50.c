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
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);

void draw_build_facility_panel(void)
{
    struct {
        int text;
        int text_2;
        int y;
        int facility;
        UINT string_id;
        unsigned int colour;
    } f;

    f.facility = 0;
    f.y = 0x32;
    f.string_id = 0x1cca;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1cd6, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_panel_text(f.text_2, 0x14, 0x1e, 0, 0xdc);
    for (; f.facility < 6; f.facility = f.facility + 1) {
        if (teams[player_team].facility_state[f.facility] == 0) {
            if (f.facility == page_choice_1) {
                f.colour = 0xdc;
            }
            else {
                f.colour = 0xb;
            }
            LoadStringA(app_instance, f.string_id, &text_buffer, 0xff);
            f.text = (int)&text_buffer;
            draw_panel_text(f.text, 0x14, f.y, 0, f.colour);
            f.y = f.y + 0x12;
        }
        f.string_id = f.string_id + 1;
    }
    if (f.y == 0x32) {
        page_choice_2 = 1;
    }
}
