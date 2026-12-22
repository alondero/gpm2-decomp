// MATCH: exact
// Oracle function at virtual address 0x00484d80.

#include "car.h"

extern int network_player;
extern unsigned int network_mode;
extern unsigned int race_list_owner;
extern unsigned char DAT_0066d3b2;
extern unsigned char race_page_open;
extern unsigned int main_window;
extern unsigned int control_count;
int no_key_action(void);
int save_screen(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int update_race_panel(unsigned int param_1, unsigned int param_2);
int draw_pick_car_on_track_page(void);
int pick_car_on_track_page_action(void);
int stop_race_clock(void);
int redraw_window(int param_1);
int find_window(int param_1);
int store_window(int param_1, unsigned int param_2);
int FUN_0050ac70(void);
unsigned int car_is_running(int param_1);

void show_pick_car_on_track_page(void)
{
    int local_c;
    int local_8;

    race_page_open = 0;
    DAT_0066d3b2 = 1;
    update_race_panel(0x40, 0);
    stop_race_clock();
    open_page(draw_pick_car_on_track_page, pick_car_on_track_page_action, no_key_action);
    add_hotspot(0, 0, 0x191, 0x280, 0x1cc);
    if (((network_mode != 0) && (race_list_owner != 200)) && ((&network_player)[0] != race_list_owner)) {
        disable_control(control_count - 1);
    }
    for (local_c = 0; local_c < 0x27; local_c = local_c + 1) {
        if (car_is_running(local_c) != 0) {
            local_8 = (int)cars[local_c].x;
            if (local_8 + 0x13 >= 0x280) {
                local_8 = 0x26d;
            }
            FUN_0044e9c0(local_c, local_8, (int)cars[local_c].y, 0x12, 0xd);
        }
    }
    show_page(0);
    save_screen();
    store_window(0, main_window);
    redraw_window(find_window(1));
    FUN_0050ac70();
}
