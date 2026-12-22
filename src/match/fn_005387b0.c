// MATCH: exact
// Oracle function at virtual address 0x005387b0.

#include "network.h"

extern int network_player;
extern int network_players;
extern unsigned char DAT_00589f00[];
extern int DAT_005487a0;
extern int DAT_005487b0;
extern int DAT_005487dc;
int FUN_00538030(int);
int FUN_00537fc0(int, int, int, int, int);
int set_cursor(int);
int FUN_00538a50();
int FUN_00538390(int);
void no_action(char *);
void start_link_poll_timer(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetComputerNameA(char *name, int *length);

int FUN_005387b0(int param_1, int param_2)
{
    char this_text[200];
    int the_result;
    int the_length;

    the_length = 0x14;
    GetComputerNameA((char *)DAT_00589f00 + 4, &the_length);
    DAT_005487b0 = param_2;
    if (param_2 != 0) {
        the_result = FUN_00538030(param_1);
        if (the_result < 0) {
            return 0;
        }
        network_player = 0;
        the_result = FUN_00537fc0((int)&DAT_005487dc, (int)(link_players[0].name), 0, 0, 0);
        link_players[network_player].team = 0;
        link_players[network_player].is_host = 1;
    } else {
        set_cursor(0x7f00);
        if (FUN_00538a50() == 0) {
            return 0;
        }
        the_result = FUN_00538390((int)&DAT_005487a0);
        if (the_result < 0) {
            return 0;
        }
        the_result = FUN_00537fc0((int)&DAT_005487dc, (int)(link_players[0].name), 0, 0, 0);
    }
    if (the_result < 0) {
        return 0;
    }
    link_players[0].connection = DAT_005487dc;
    network_players++;
    sprintf(this_text, "num=%d", network_players);
    no_action(this_text);
    start_link_poll_timer(0);
    return 1;
}
