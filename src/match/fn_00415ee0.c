// MATCH: exact
// Oracle function at virtual address 0x00415ee0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char page_choice_2;
extern unsigned char marked_hire_seat;
extern unsigned char chosen_seat;
extern int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, int place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(int flags);
int draw_pick_driver_to_hire_panel(void);
int pick_driver_to_hire_panel_action(void);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);

void show_pick_driver_to_hire_panel(void)
{
    char *text4_2;
    char *text3_2;
    char *text2_2;
    char *text1_2;
    char *text0_2;
    int other_team;
    int local_1;
    int i;
    int local_8;

    other_team = 0;
    local_1 = 0;
    chosen_seat = player_team == 0;
    marked_hire_seat = (char)page_choice_2;
    do {
        local_8 = find_driver(chosen_seat, marked_hire_seat);
        if ((local_8 != 0) && (driver_has_next_contract(local_8) == 0)) {
            local_1 = 1;
        }
        if (!local_1) {
            marked_hire_seat++;
            if (marked_hire_seat == 3) {
                marked_hire_seat = 0;
                chosen_seat++;
                if (chosen_seat >= 13) {
                    chosen_seat = 0;
                }
            }
        }
    } while (!local_1);
    LoadStringA(app_instance, 0x1914, &text_buffer, 0xff);
    text0_2 = &text_buffer;
    open_panel(text0_2, 0, 0, 1, (void *)draw_pick_driver_to_hire_panel, (void *)pick_driver_to_hire_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    text1_2 = &text_buffer;
    add_panel_control(0, text1_2, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    text2_2 = &text_buffer;
    add_panel_control(0, text2_2, 0, 0, 2, 0x66, 2, 0, 0x5000);
    LoadStringA(app_instance, 0x200b, &text_buffer, 0xff);
    text3_2 = &text_buffer;
    add_panel_control(0, text3_2, 0, 0, 2, 0x72, 1, 0, 0x6000);
    LoadStringA(app_instance, 0x2738, &text_buffer, 0xff);
    text4_2 = &text_buffer;
    add_panel_control(0, text4_2, 0x10e, 0, 3, 0x65, 1, 0, 0x4000);
    i = panel_y + 0x1c;
    for (; other_team < 0xd; other_team = other_team + 1) {
        if ((player_team != other_team) && (teams[other_team].control != 2)) {
            add_panel_hotspot(other_team, 0xb0, i, 400, 0x10);
            i = i + 0x10;
        }
    }
    show_panel(0);
}
