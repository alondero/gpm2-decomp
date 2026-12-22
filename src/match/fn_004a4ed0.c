// MATCH: exact
// Oracle function at virtual address 0x004a4ed0.

#include "team.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned char DAT_00718b24;
int no_key_action(void);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int draw_banned_teams_page(void);
int banned_teams_page_action(void);
int show_transport_page(void);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);

void show_banned_teams_page(void)
{
    unsigned int local_10;
    int local_c;
    int local_8;

    local_8 = 0;
    for (local_c = 0; local_c < 0xd; local_c = local_c + 1) {
        if (teams[local_c].absent != 0) {
            local_8 = local_8 + 1;
        }
    }
    if ((network_mode != 0) && (network_player == 0)) {
        local_10 = 0xc;
        if (local_8 == 0) {
            local_10 = 0xb;
        }
        send_packet(0x1d, 0, 0xfe, 0, &local_10, 4);
    }
    if (local_8 == 0) {
        show_transport_page();
    }
    else {
        open_page(draw_banned_teams_page, banned_teams_page_action, no_key_action);
        if ((network_mode != 0) && (network_player != 0)) {
        }
        else {
            add_control(0, &DAT_00718b24, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        }
        show_page(0);
    }
}
