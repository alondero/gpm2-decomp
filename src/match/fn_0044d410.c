// MATCH: exact
// Oracle function at virtual address 0x0044d410.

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
extern int network_players;
extern unsigned char team_names;
extern int network_game;
int set_up_new_game(void);
int move_players_first(void);
int log_players(void);
int no_action(void);
char send_link_packet(int target, unsigned int data, unsigned int size);
int memcpy();
int strcpy();

void start_link_game(unsigned char is_starting)
{
    unsigned int network_2[50];
    unsigned int index_2;
    int this_machine;
    struct {
        unsigned char ac;
        unsigned char ab;
        unsigned char is_starting;
        unsigned char buffer[136];
    } the_packet;
    unsigned int this_length;
    int counter_9;
    char unused_13[16];
    unsigned int result_a;

    for (counter_9 = 0; counter_9 < 0xe; counter_9 = counter_9 + 1) {
        teams[counter_9].control = 0;
    }
    for (this_machine = 0; network_players > this_machine; this_machine = this_machine + 1) {
        index_2 = (unsigned int)link_players[this_machine].team;
        teams[index_2].difficulty = link_players[this_machine].difficulty;
        teams[index_2].control = 1;
        this_length = 200;
        result_a = (*(int (__stdcall **)(int, int, unsigned int *, unsigned int *))(*(int *)network_game + 0x54))
            (network_game, link_players[this_machine].connection,
            network_2, &this_length);
        strcpy(link_machines[this_machine].name, (char *)network_2[2]);
        move_players_first();
    }
    for (this_machine = 0; network_players > this_machine; this_machine = this_machine + 1) {
        strcpy(link_players[this_machine].name,
            &team_names + (unsigned int)teams[this_machine].name * 0x14);
    }
    teams[13].control = 2;
    teams[12].control = 2;
    teams[11].control = 2;
    set_up_new_game();
    no_action("sending DP_MSG_NET_MACHINE");
    the_packet.ac = 8;
    the_packet.ab = (unsigned char)network_players;
    the_packet.is_starting = is_starting;
    memcpy(the_packet.buffer, &link_players[0], 0x88);
    send_link_packet(0xfb, &the_packet.ac, 0x8b);
    log_players();
}
