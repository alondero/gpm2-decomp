// MATCH: exact
// Oracle function at virtual address 0x0045ebd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned int DAT_0068040c;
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
    int this_count;
    int the_table[16];
    int cache_9;
    int counter_a;
    int this_address;

    counter_a = 0;
    this_count = 0;
    the_table[0] = 0x31;
    the_table[1] = 0x32;
    the_table[2] = 0x33;
    the_table[3] = 0x34;
    the_table[4] = 0x35;
    the_table[5] = 0x36;
    the_table[6] = 0x37;
    the_table[7] = 0x38;
    the_table[8] = 0x71;
    the_table[9] = 0x77;
    the_table[10] = 0x65;
    the_table[0xb] = 0x72;
    the_table[0xc] = 0x74;
    the_table[0xd] = 0x79;
    the_table[0xe] = 0x75;
    the_table[0xf] = 0x69;
    DAT_0068040c = page_choice_1;
    cache_9 = page_choice_1;
    LoadStringA(app_instance, 0x1ac2, &text_buffer, 0xff);
    this_address = (int)&text_buffer;
    open_panel(this_address, 0x140, 0x180, 0, draw_other_car_designs_panel, other_car_designs_panel_action);
    add_panel_buttons(2);
    for (; counter_a < 0xd; counter_a = counter_a + 1) {
        if (teams[counter_a].control != 2) {
            add_panel_hotspot(counter_a, 0x12, this_count * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = the_table[this_count];
            if (cache_9 + 0 == counter_a) {
                page_choice_1 = this_count;
            }
            this_count = this_count + 1;
        }
    }
    show_panel(0);
}
