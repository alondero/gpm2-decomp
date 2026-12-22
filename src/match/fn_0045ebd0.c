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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_other_car_designs_panel(void);
int other_car_designs_panel_action(void);

void show_other_car_designs_panel(void)
{
    struct {
        int address;
        int cache;
        int counter;
        int table[16];
        int count;
    } local_50;

    local_50.counter = 0;
    local_50.count = 0;
    local_50.table[0] = 0x31;
    local_50.table[1] = 0x32;
    local_50.table[2] = 0x33;
    local_50.table[3] = 0x34;
    local_50.table[4] = 0x35;
    local_50.table[5] = 0x36;
    local_50.table[6] = 0x37;
    local_50.table[7] = 0x38;
    local_50.table[8] = 0x71;
    local_50.table[9] = 0x77;
    local_50.table[10] = 0x65;
    local_50.table[0xb] = 0x72;
    local_50.table[0xc] = 0x74;
    local_50.table[0xd] = 0x79;
    local_50.table[0xe] = 0x75;
    local_50.table[0xf] = 0x69;
    DAT_0068040c = page_choice_1;
    local_50.cache = page_choice_1;
    LoadStringA(app_instance, 0x1ac2, &text_buffer, 0xff);
    local_50.address = (int)&text_buffer;
    open_panel(local_50.address, 0x140, 0x180, 0, draw_other_car_designs_panel, other_car_designs_panel_action);
    add_panel_buttons(2);
    for (; local_50.counter < 0xd; local_50.counter = local_50.counter + 1) {
        if (teams[local_50.counter].control != 2) {
            add_panel_hotspot(local_50.counter, 0x12, local_50.count * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = local_50.table[local_50.count];
            if (local_50.cache + 0 == local_50.counter) {
                page_choice_1 = local_50.count;
            }
            local_50.count = local_50.count + 1;
        }
    }
    show_panel(0);
}
