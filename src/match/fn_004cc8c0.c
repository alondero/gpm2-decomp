// MATCH: exact
// Oracle function at virtual address 0x004cc8c0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "rules.h"
#include "driver.h"
#include "team.h"
#include "message_type.h"

extern unsigned char text_buffer[];
extern unsigned char DAT_0069cf0c;
extern short race_index;
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int swap_driver_records(int driver, int other_driver);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int rand();
int sprintf();

void fill_empty_seats(int team, int other_team)
{
    int row_2;
    struct {
        int count_7;
        int the_values[6];
    } packet_a;
    struct driver *driver_2;
    short *compound_9;
    int session_n;
    int durability_2;
    int *out_2;
    char text_9[200];
    int slot_9;

    for (row_2 = team; row_2 <= other_team; row_2 = row_2 + 1) {
        packet_a.count_7 = 0;
        out_2 = packet_a.the_values;
        if (teams[row_2].control != 2) {
            for (session_n = 0; session_n < 3; session_n = session_n + 1) {
                if ((find_driver(row_2, session_n) == 0) &&
                    ((teams[row_2].control == 0 || (session_n < 2)))) {
                    slot_9 = 0;
                    while (((drivers[slot_9].retired != 0 ||
                        (drivers[slot_9].team != 14)) && (slot_9 < 0x4e))) {
                        slot_9 = slot_9 + 1;
                    }
                    if (slot_9 >= 0x4e) {
                        slot_9 = (int)(char)swap_driver_records(0xffffffff, slot_9);
                    }
                    else {
                        driver_2 = &drivers[slot_9];
                    }
                    durability_2 = ((rand() * 2) / 0x7fff) * 0x10 + ((unsigned int)rules.races_in_season - (int)race_index);
                    if (teams[row_2].control == 1) {
                        durability_2 = 1;
                    }
                    else {
                        if (driver_has_next_contract(slot_9) != 0) {
                            compound_9 = (short *)next_contract(row_2, session_n);
                            if (compound_9[25] > 0) {
                                durability_2 = (int)compound_9[25];
                            }
                            else {
                                durability_2 = 1;
                            }
                        }
                    }
                    driver_2->team = (unsigned char)row_2;
                    driver_2->seat = (unsigned char)session_n;
                    driver_2->contract_races_left = (unsigned char)durability_2;
                    driver_2->contract_races = driver_2->contract_races_left;
                    if (teams[row_2].control == 1) {
                        sprintf(text_9, load_text(0x23a0), load_title(session_n + 0x134), driver_name(slot_9));
                        if (network.mode != 0) goto message_done;
                    message_body:
                        show_message_box(main_window, text_9, load_text(0x2201), 0);
                    message_done:
                        ;
                        *out_2 = session_n;
                        out_2 = out_2 + 1;
                        *out_2 = slot_9;
                        out_2 = out_2 + 1;
                        packet_a.count_7 = packet_a.count_7 + 1;
                    }
                }
            }
            if ((network.mode != 0) && (network.player == 0)) {
                if ((row_2 >= 0) && (network.players > row_2)) {
                    send_packet(MSG_STAND_IN_DRIVERS, 0, row_2, 0, &packet_a.count_7, 0x1c);
                }
            }
        outer_bottom:
            ;
        }
    }
}
