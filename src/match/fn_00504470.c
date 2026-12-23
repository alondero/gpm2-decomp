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

extern unsigned char dde_queue_place;
extern unsigned char dde_queue_length;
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

void start_network_game(int mode)
{
    char this_name[200];
    unsigned int m;
#pragma pack(push, 1)
    struct {
        unsigned char packet_kind[2];
        unsigned int field_1;
        unsigned int field_2;
        unsigned int field_3;
        unsigned int player_numbers;
        unsigned char local_19e_pad[2];
    } this_packet;
#pragma pack(pop)
    int the_team;
    int n;
    struct {
        unsigned char data;
        unsigned char buffer[199];
    } packet;
    int player_count;

    m = 0;
    network_mode = 2;
    link_choice = 2;
    if (dde_game_started != 0) {
        dde_queue_length = 0;
        dde_queue_place = dde_queue_length;
        player_count = dde_connections + 1;
        network_players = player_count;
        network_player = 0;
        for (the_team = 0; the_team < 0xe; the_team = the_team + 1) {
            teams[the_team].control = 0;
        }
        for (m = 0; (int)m < player_count; m = m + 1) {
            the_team = 0;
            goto player_scan_test;
        player_scan_increment:
            the_team = the_team + 1;
        player_scan_test:
            if (the_team < 0xd) {
                if (strcmp(&team_names + (unsigned int)teams[the_team].name * 0x14,
                    link_machines[m].team_name) == 0) {
                }
                else {
                    goto player_scan_increment;
                }
            }
        player_scan_done:
            ;
            link_players[m].number = (short)m;
            link_players[m].is_host = 0;
            teams[the_team].control = 1;
            if (m == 0) {
                teams[the_team].difficulty = difficulty_choice;
            }
            else {
                teams[the_team].difficulty = link_machines[m].difficulty;
            }
            move_players_first();
        }
        for (n = 1; n < 4; n = n + 1) {
            if (link_machines[n].conversation != 0) {
                teams[link_machines[n].team].difficulty =
                    link_machines[n].difficulty;
            }
        }
        teams[13].control = 2;
        teams[12].control = 2;
        teams[11].control = 2;
        link_players[0].is_host = 1;
        m = 1;
        goto send_test;
    send_increment:
        m = m + 1;
    send_test:
        if (player_count > (int)m) {
            this_packet.packet_kind[0] = 0x1f;
            this_packet.packet_kind[1] = 0;
            this_packet.field_1 = 0x16;
            this_packet.field_2 = 0;
            this_packet.field_3 = 0;
            this_packet.player_numbers = player_count << 8 | m;
            packet.data = (unsigned char)m;
            memcpy(packet.buffer, &this_packet.packet_kind[0], 0x12);
            send_dde_packet(m, &packet.data, 0x13);
            goto send_increment;
        }
    send_done:
        ;
        set_up_new_game();
        if (mode == 2) {
            save_or_load(8, "");
        }
        loading_link_game = 1;
        players_ready = 0;
        waiting_for_link_players = 1;
        sprintf(this_name, "%s\\SaveGame.Net", &game_folder);
        save_or_load(1, this_name);
        send_file(0xfb, this_name, 0x62);
        show_waiting_notice();
        loading_link_game = 0;
    }
}
