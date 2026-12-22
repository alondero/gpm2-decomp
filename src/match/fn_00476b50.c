// MATCH: exact
// Oracle function at virtual address 0x00476b50.

#include "control.h"
#include "team.h"

extern unsigned int page_choice_1;
extern unsigned short game_options;
extern short player_team;
extern unsigned int control_count;
extern unsigned char DAT_00717e60;
extern unsigned char DAT_00717e64;
int ignore_key(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
unsigned int FUN_00464e40(unsigned int param_1);
int draw_acquire_technology_page(void);
int acquire_technology_page_action(void);
int show_advice_panel(int param_1);

void show_acquire_technology_page(void)
{
    struct {
        int copy;
        int count;
        int values [17];
    } s;

    s.values[0] = 0;
    s.count = 0;
    s.values[1] = 0x31;
    s.values[2] = 0x32;
    s.values[3] = 0x33;
    s.values[4] = 0x34;
    s.values[5] = 0x35;
    s.values[6] = 0x36;
    s.values[7] = 0x37;
    s.values[8] = 0x38;
    s.values[9] = 0x71;
    s.values[10] = 0x77;
    s.values[0xb] = 0x65;
    s.values[0xc] = 0x72;
    s.values[0xd] = 0x74;
    s.values[0xe] = 0x79;
    s.values[0xf] = 0x75;
    s.values[0x10] = 0x69;
    if (player_team == 0) {
        page_choice_1 = 1;
    }
    else {
        page_choice_1 = 0;
    }
    page_choice_1 = 0xffffffff;
    open_page(draw_acquire_technology_page, acquire_technology_page_action, ignore_key);
    add_control(0, &DAT_00717e60, 500, 0x199, 2, 0x71, 0, 9, 0);
    add_control(0, &DAT_00717e64, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
    for (; s.values[0] < 0xd; s.values[0] = s.values[0] + 1) {
        if ((((&player_team)[0] + 0) != s.values[0]) && (teams[s.values[0]].control != 2)) {
            if (FUN_00464e40(s.values[0]) == 0) {
                s.copy = s.count;
                s.count = s.count + 1;
                add_hotspot(s.values[0], 0x28, s.copy * 0x10 + 0x6e, 0x14a, 0x10);
                page_controls[control_count - 1].key = s.values[s.count];
            }
        }
    }
    page_controls[1].value = s.count;
    add_icon_bar();
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x23);
    }
}
