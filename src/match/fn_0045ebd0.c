// MATCH: exact
// Oracle function at virtual address 0x0045ebd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned int kept_choice;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_other_car_designs_panel(void);
int other_car_designs_panel_action(void);

void show_other_car_designs_panel(void)
{
    int counter_a_4 = 0;
    int this_count = 0;
    int cache_9;
    int the_table[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };
    int this_address;

    kept_choice = page_choice_1;
    cache_9 = page_choice_1;
    LoadStringA(app_instance, 0x1ac2, &text_buffer, 0xff);
    this_address = (int)&text_buffer;
    open_panel(this_address, 0x140, 0x180, 0, draw_other_car_designs_panel, other_car_designs_panel_action);
    add_panel_buttons(2);
    for (; counter_a_4 < 0xd; counter_a_4 = counter_a_4 + 1) {
        if (teams[counter_a_4].control != 2) {
            add_panel_hotspot(counter_a_4, 0x12, this_count * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = the_table[this_count];
            if (cache_9 + 0 == counter_a_4) {
                page_choice_1 = this_count;
            }
            this_count = this_count + 1;
        }
    }
    show_panel(0);
}
