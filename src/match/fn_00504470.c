// MATCH: exact
// Oracle function at virtual address 0x00504470.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcmp strcmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcmp
#include "network.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern unsigned char dde_queue_place;
extern unsigned char dde_queue_length;
extern unsigned char DAT_0054ccf2;
extern unsigned int link_choice;
extern unsigned int network_player;
extern unsigned int network_players;
extern unsigned int network_mode;
extern unsigned int loading_link_game;
extern unsigned char players_ready;
extern unsigned char difficulty_choice;
extern unsigned char team_names;
extern unsigned char game_folder;
extern unsigned int dde_game_started;
extern unsigned int dde_connections;
extern unsigned int waiting_for_link_players;
int set_up_new_game(void);
int move_players_first(void);
int save_or_load(int mode, char *name);
int send_file(unsigned int target, LPCSTR name, unsigned char kind);
int show_waiting_notice(void);
int send_dde_packet(unsigned int machine, unsigned int data, unsigned int size);
int memcpy();
int sprintf();
int strcmp();

void start_network_game(int param_1)
{
#pragma pack(push, 1)
    struct frame {
        int i;
        unsigned int j;
        unsigned char local_4[2];
        unsigned int local_1ae;
        unsigned int local_1aa;
        unsigned int local_1a6;
        unsigned int local_1a2;
        unsigned char local_19e_pad[2];
        unsigned char data;
        unsigned char buffer [199];
        int local_d4;
        int team;
        char name [200];
    } f;
#pragma pack(pop)

    f.j = 0;
    network_mode = 2;
    link_choice = 2;
    if (dde_game_started != 0) {
        dde_queue_length = 0;
        dde_queue_place = dde_queue_length;
        f.local_d4 = dde_connections + 1;
        network_players = f.local_d4;
        network_player = 0;
        for (f.team = 0; f.team < 0xe; f.team = f.team + 1) {
            teams[f.team].control = 0;
        }
        for (f.j = 0; (int)f.j < f.local_d4; f.j = f.j + 1) {
            f.team = 0;
            goto player_scan_test;
        player_scan_increment:
            f.team = f.team + 1;
        player_scan_test:
            if (f.team < 0xd) {
                if (strcmp(&team_names + (unsigned int)teams[f.team].name * 0x14,
                    link_machines[f.j].team_name) == 0) {
                }
                else {
                    goto player_scan_increment;
                }
            }
        player_scan_done:
            ;
            link_players[f.j].number = (short)f.j;
            link_players[f.j].is_host = 0;
            teams[f.team].control = 1;
            if (f.j == 0) {
                teams[f.team].difficulty = difficulty_choice;
            }
            else {
                teams[f.team].difficulty = (&DAT_0054ccf2)[f.j * 0x46];
            }
            move_players_first();
        }
        for (f.i = 1; f.i < 4; f.i = f.i + 1) {
            if (link_machines[f.i].conversation != 0) {
                teams[link_machines[f.i].team].difficulty =
                    (&DAT_0054ccf2)[f.i * 0x46];
            }
        }
        teams[13].control = 2;
        teams[12].control = 2;
        teams[11].control = 2;
        link_players[0].is_host = 1;
        f.j = 1;
        goto send_test;
    send_increment:
        f.j = f.j + 1;
    send_test:
        if (f.local_d4 > (int)f.j) {
            f.local_4[0] = 0x1f;
            f.local_4[1] = 0;
            f.local_1ae = 0x16;
            f.local_1aa = 0;
            f.local_1a6 = 0;
            f.local_1a2 = f.local_d4 << 8 | f.j;
            f.data = (unsigned char)f.j;
            memcpy(f.buffer, &f.local_4[0], 0x12);
            send_dde_packet(f.j, &f.data, 0x13);
            goto send_increment;
        }
    send_done:
        ;
        set_up_new_game();
        if (param_1 == 2) {
            save_or_load(8, "");
        }
        loading_link_game = 1;
        players_ready = 0;
        waiting_for_link_players = 1;
        sprintf(f.name, "%s\\SaveGame.Net", &game_folder);
        save_or_load(1, f.name);
        send_file(0xfb, f.name, 0x62);
        show_waiting_notice();
        loading_link_game = 0;
    }
}
