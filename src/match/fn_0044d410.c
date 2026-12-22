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
extern int unused_10;
extern int unused_11;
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

void start_link_game(unsigned char param_1)
{
    struct frame {
        unsigned int network[50];
        unsigned int index;
        int machine;
        unsigned char ac;
        unsigned char ab;
        unsigned char aa;
        unsigned char buffer[136];
        unsigned int length;
        int counter;
        unsigned char pad[16];
        unsigned int result;
    } f;

    for (f.counter = 0; f.counter < 0xe; f.counter = f.counter + 1) {
        teams[f.counter].control = 0;
    }
    for (f.machine = 0; (network_players + 0) > f.machine; f.machine = f.machine + 1) {
        f.index = (unsigned int)link_players[f.machine].team;
        teams[f.index].difficulty = link_players[f.machine].difficulty;
        teams[f.index].control = 1;
        f.length = 200;
        f.result = (*(int (__stdcall **)(int, int, unsigned int *, unsigned int *))(*(int *)network_game + 0x54))
            (network_game, link_players[f.machine].connection,
            f.network, &f.length);
        strcpy(link_machines[f.machine].name, (char *)f.network[2]);
        move_players_first();
    }
    for (f.machine = 0; (network_players + 0) > f.machine; f.machine = f.machine + 1) {
        strcpy(link_players[f.machine].name,
            &team_names + (unsigned int)teams[f.machine].name * 0x14);
    }
    teams[13].control = 2;
    teams[12].control = 2;
    teams[11].control = 2;
    set_up_new_game();
    no_action("sending DP_MSG_NET_MACHINE");
    f.ac = 8;
    f.ab = (unsigned char)network_players;
    f.aa = param_1;
    memcpy(f.buffer, &link_players[0], 0x88);
    send_link_packet(0xfb, &f.ac, 0x8b);
    log_players();
}
