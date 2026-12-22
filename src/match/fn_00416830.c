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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_area(unsigned int value, unsigned int left, unsigned int top, unsigned int right, unsigned int bottom);
int show_panel(unsigned char flags);
int draw_pick_driver_to_view_panel(void);
int pick_driver_to_view_panel_action(void);

void show_pick_driver_to_view_panel(void)
{
    struct {
        int title;
        int count;
        int team;
        int dead;
    } s;

    s.team = 0;
    s.count = 0;
    s.dead = scratch_buffer;
    DAT_006b756c = (unsigned char)page_subject;
    LoadStringA(app_instance, 0x1914, &text_buffer, 0xff);
    s.title = (int)&text_buffer;
    open_panel(s.title, 0, 0, 1, draw_pick_driver_to_view_panel, pick_driver_to_view_panel_action);
    add_panel_buttons(2);
    for (; s.team < 0xd; s.team = s.team + 1) {
        if (teams[s.team].control != 2) {
            add_panel_area(s.team, panel_x + 0x10, s.count * 0x10 + 0x60,
                panel_width + panel_x - 0x10, s.count * 0x10 + 0x71);
            s.count = s.count + 1;
        }
    }
    show_panel(0);
}
