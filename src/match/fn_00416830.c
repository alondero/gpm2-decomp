// MATCH: exact
// Oracle function at virtual address 0x00416830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_006b756c;
extern unsigned char text_buffer;
extern unsigned char page_subject;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int scratch_buffer;
extern unsigned int panel_width;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_panel(unsigned char param_1);
int draw_pick_driver_to_view_panel(void);
int pick_driver_to_view_panel_action(void);

void show_pick_driver_to_view_panel(void)
{
    struct {
        int pp;
        int local_10;
        int local_c;
        int dead;
    } s;

    s.local_c = 0;
    s.local_10 = 0;
    s.dead = scratch_buffer;
    DAT_006b756c = (unsigned char)page_subject;
    LoadStringA(app_instance, 0x1914, &text_buffer, 0xff);
    s.pp = (int)&text_buffer;
    open_panel(s.pp, 0, 0, 1, draw_pick_driver_to_view_panel, pick_driver_to_view_panel_action);
    add_panel_buttons(2);
    for (; s.local_c < 0xd; s.local_c = s.local_c + 1) {
        if (teams[s.local_c].control != 2) {
            add_panel_area(s.local_c, panel_x + 0x10, s.local_10 * 0x10 + 0x60,
                panel_width + panel_x - 0x10, s.local_10 * 0x10 + 0x71);
            s.local_10 = s.local_10 + 1;
        }
    }
    show_panel(0);
}
