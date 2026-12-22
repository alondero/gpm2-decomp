// MATCH: exact
// Oracle function at virtual address 0x0052e690.

#include "car.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern unsigned char DAT_0064604f;
extern short DAT_0066d3bc;
extern unsigned char session_type;
extern char DAT_0067d9d0[];
extern short two_cars_view_on;
extern short DAT_0067da2c;
extern short DAT_0067da2e;
extern short DAT_0067da30;
extern short DAT_0067da32;
extern short DAT_0067da34;
extern int draw_two_cars_panel();
extern int FUN_0052e2d0();
extern int send_race_action();
extern int memcpy();

void FUN_0052e690(int param_1, int param_2, int param_3)
{
    int local_4;

    if (session_type != 5) {
    }
    else {
        if (network_mode != 0 && network_player == 0 && DAT_0064604f != 0) {
            send_race_action(0, param_1, 0x6f, param_2, param_3);
            if (param_2 < 0) {
            }
            else {
                local_4 = 1;
                if (cars[param_2].position == 0) {
                    local_4 = 1;
                }
                else {
                    if (network_mode == 0x63 || network_mode == 1) {
                        if (teams[cars[param_2].team].control == 1 || (param_3 != -1 && teams[cars[param_3].team].control == 1)) {
                            local_4 = 1;
                        }
                        else {
                            local_4 = 0;
                        }
                    }
                }
                if (local_4 != 0) {
                    FUN_0052e2d0();
                }
            }
        }
        if (two_cars_view_on == 0) {
        }
        else {
            if (DAT_0067da2c >= 0x13) {
                DAT_0067da2c--;
            }
            for (local_4 = DAT_0067da2c; local_4 >= 0; local_4--) {
                memcpy((int)(DAT_0067d9d0 + (local_4 + 1) * 0xa + 0x5e), (int)(DAT_0067d9d0 + local_4 * 0xa + 0x5e), 0xa);
            }
            DAT_0067da2e = param_1;
            DAT_0067da30 = param_2;
            DAT_0067da32 = param_3;
            DAT_0067da34 = DAT_0066d3bc;
            DAT_0067da2c++;
            if (param_1 <= 2 && param_2 > 2 && cars[param_2].position != 0) {
            }
            switch (param_1) {
                break;
            default:
                break;
            }
            draw_two_cars_panel(0xffff, 1);
        }
    }
}
