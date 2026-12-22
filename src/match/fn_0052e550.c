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

void FUN_0052e550(int param_1, int param_2, int param_3)
{
    if (network_mode != 0 && network_player == 0) {
        send_race_action(0, param_1, 0x6f, param_2, param_3);
    }
    if (two_cars_view_on == 0) {
        return;
    }
    if (DAT_00695f00 != (int)draw_two_cars_page && windows[0].page_draw != (int)draw_two_cars_page) {
        return;
    }
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10) = param_1;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 2) = param_2;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 4) = param_3;
    *(short *)(DAT_0067da2e + DAT_0067da2c * 10 + 6) = DAT_0066d3bc;
    DAT_0067da2c++;
    if (param_2 > 2 && cars[param_2].position != 0) {
    }
    if (network_mode != 0 && network_player != 0) {
    } else {
        draw_two_cars_panel(0xffff, 1);
    }
    FUN_0052e910();
}
