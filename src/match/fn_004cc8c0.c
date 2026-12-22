// MATCH: exact
// Oracle function at virtual address 0x004cc8c0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "driver.h"
#include "team.h"

extern int network_player;
extern int network_players;
extern int network_mode;
extern unsigned char races_in_season;
extern short race_index;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned char * driver_name(int driver);
int FUN_00427580(int driver, int other_driver);
unsigned char * next_contract(int team, int role);
unsigned int driver_has_next_contract(unsigned int driver);
int find_driver(unsigned int team, unsigned int seat);
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
unsigned int send_packet(int type, int param_2, int target, unsigned int flags);
int rand();
int sprintf();

void FUN_004cc8c0(int team, int other_team)
{
    struct {
        int caption_string;
        int format_string;
        int name_string;
        int row;
        int count;
        int values[6];
        unsigned char *record;
        int compound;
        int session;
        int durability;
        int *out;
        char text[200];
        int slot;
    } f;

    for (f.row = team; f.row <= other_team; f.row = f.row + 1) {
        f.count = 0;
        f.out = f.values;
        if (teams[f.row].control != 2) {
            for (f.session = 0; f.session < 3; f.session = f.session + 1) {
                if ((find_driver(f.row, f.session) == 0) &&
                    ((teams[f.row].control == 0 || (f.session < 2)))) {
                    f.slot = 0;
                    while (((drivers[f.slot].retired != 0 ||
                        (drivers[f.slot].team != 14)) && (f.slot < 0x4e))) {
                        f.slot = f.slot + 1;
                    }
                    if (f.slot >= 0x4e) {
                        f.slot = (int)(char)FUN_00427580(0xffffffff, f.slot);
                    }
                    else {
                        f.record = &drivers[f.slot];
                    }
                    f.durability = ((rand() * 2) / 0x7fff) * 0x10 + ((unsigned int)races_in_season - (int)race_index);
                    if (teams[f.row].control == 1) {
                        f.durability = 1;
                    }
                    else {
                        if (driver_has_next_contract(f.slot) != 0) {
                            f.compound = (int)next_contract(f.row, f.session);
                            if (*(short *)(f.compound + 0x32) > 0) {
                                f.durability = (int)*(short *)(f.compound + 0x32);
                            }
                            else {
                                f.durability = 1;
                            }
                        }
                    }
                    f.record[1] = (unsigned char)f.row;
                    f.record[2] = (unsigned char)f.session;
                    f.record[9] = (unsigned char)f.durability;
                    f.record[8] = f.record[9];
                    if (teams[f.row].control == 1) {
                        LoadStringA(app_instance, f.session + 0x134, &title_buffer, 0xff);
                        f.name_string = (int)&title_buffer;
                        LoadStringA(app_instance, 0x23a0, &text_buffer, 0xff);
                        f.format_string = (int)&text_buffer;
                        sprintf(f.text, f.format_string, f.name_string, driver_name(f.slot));
                        if (network_mode != 0) goto message_done;
                    message_body:
                        LoadStringA(app_instance, 0x2201, &text_buffer, 0xff);
                        f.caption_string = (int)&text_buffer;
                        show_message_box(main_window, f.text, f.caption_string, 0);
                    message_done:
                        ;
                        *f.out = f.session;
                        f.out = f.out + 1;
                        *f.out = f.slot;
                        f.out = f.out + 1;
                        f.count = f.count + 1;
                    }
                }
            }
            if ((network_mode != 0) && (network_player == 0)) {
                if ((f.row >= 0) && (((network_players + 0) + 0) > f.row)) {
                    send_packet(0x55, 0, f.row, 0, &f.count, 0x1c);
                }
            }
        outer_bottom:
            ;
        }
    }
}
