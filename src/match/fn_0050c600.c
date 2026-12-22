// MATCH: exact
// Oracle function at virtual address 0x0050c600.

#include "car.h"
#include "team.h"

typedef int code();

extern int network_player;
extern int network_mode;
extern short DAT_00651596;
extern short DAT_00651b0c;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
extern char race_page_open;
int no_key_action(void);
int palette_is_black(void);
unsigned int FUN_00487130(void);
int start_race_clock(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_00489dd0(unsigned int param_1, int param_2);
int fade_to_black(code *param_1);
int show_qualifying_times_page(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_0050c940(int param_1, short param_2);
int FUN_0050ca80();

void FUN_0050c600(void)
{
    unsigned int local_10;
    unsigned int local_c;
    int local_8;

    race_view_on = 0;
    race_page_open = 1;
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    DAT_00651596 = 0x23;
    DAT_00651b0c = DAT_00651596;
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        if ((teams[cars[local_8].team].control == 1) &&
            (cars[local_8].best_minutes == 9999) &&
            (cars[local_8].status < 8)) {
            if (!((cars[local_8].state != 0x87) &&
                (cars[local_8].state != 0x82) &&
                (cars[local_8].lap < cars[local_8].lap_limit))) {
            }
            else {
                if (!((cars[local_8].state != 8) &&
                    (cars[local_8].state != 0x85))) {
                }
                else {
                    if (!(target_weather < 2)) {
                        FUN_0050ca80(local_8, FUN_00487130(), 0);
                    }
                    if (cars[local_8].fuel_laps < 5) {
                        cars[local_8].fuel_laps = 5;
                    }
                    FUN_00489aa0(cars[local_8].seat,
                        (int)cars[local_8].team);
                    FUN_00489dd0(cars[local_8].seat,
                        (int)cars[local_8].team);
                    FUN_0050c940(local_8, local_8 * 6 + 0x14);
                }
            }
        }
    }
    show_qualifying_times_page(1);
    start_race_clock();
    if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
        local_10 = 8;
        local_c = 0;
        send_packet(0x1d, 0, 0xfd, 0, &local_10, 8);
    }
}
