// MATCH: exact
// Oracle function at virtual address 0x0052e550.

#include "window.h"
#include "car.h"

extern int network_player;
extern int network_mode;
extern short DAT_0066d3bc;
extern short two_cars_view_on;
extern short DAT_0067da2c;
extern unsigned char DAT_0067da2e[];
extern int DAT_00695f00;
int draw_two_cars_page();
void draw_two_cars_panel();
void FUN_0052e910();
void send_race_action();

void FUN_0052e550(int car, int other_car, int pit_request)
{
    if (network_mode != 0 && network_player == 0) {
        send_race_action(0, car, 0x6f, other_car, pit_request);
    }
    if (two_cars_view_on == 0) {
        return;
    }
    if (DAT_00695f00 != (int)draw_two_cars_page && windows[0].page_draw != (int)draw_two_cars_page) {
        return;
    }
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10) = car;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 2) = other_car;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 4) = pit_request;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 6) = DAT_0066d3bc;
    DAT_0067da2c++;
    if (other_car > 2 && cars[other_car].position != 0) {
    }
    if (network_mode != 0 && network_player != 0) {
    } else {
        draw_two_cars_panel(0xffff, 1);
    }
    FUN_0052e910();
}
