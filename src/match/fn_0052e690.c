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

void FUN_0052e690(int incident, int car, int other_car)
{
    int i;

    if (session_type != 5) {
    }
    else {
        if (network_mode != 0 && network_player == 0 && DAT_0064604f != 0) {
            send_race_action(0, incident, 0x6f, car, other_car);
            if (car < 0) {
            }
            else {
                i = 1;
                if (cars[car].position == 0) {
                    i = 1;
                }
                else {
                    if (network_mode == 0x63 || network_mode == 1) {
                        if (teams[cars[car].team].control == 1 || (other_car != -1 && teams[cars[other_car].team].control == 1)) {
                            i = 1;
                        }
                        else {
                            i = 0;
                        }
                    }
                }
                if (i != 0) {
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
            for (i = DAT_0067da2c; i >= 0; i--) {
                memcpy((int)(DAT_0067d9d0 + (i + 1) * 0xa + 0x5e), (int)(DAT_0067d9d0 + i * 0xa + 0x5e), 0xa);
            }
            DAT_0067da2e = incident;
            DAT_0067da30 = car;
            DAT_0067da32 = other_car;
            DAT_0067da34 = DAT_0066d3bc;
            DAT_0067da2c++;
            if (incident <= 2 && car > 2 && cars[car].position != 0) {
            }
            switch (incident) {
                break;
            default:
                break;
            }
            draw_two_cars_panel(0xffff, 1);
        }
    }
}
