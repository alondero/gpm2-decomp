// MATCH: exact
// Oracle function at virtual address 0x005081b0.

#include "network.h"

extern int connecting_timer_proc;
extern int connecting_timer_id;
extern int network_player;
int show_link_team_selection_panel();
void repeat_connection_question();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void show_team_selection_when_connected()
{
    show_link_team_selection_panel();
    goto done;
    if (link_players[network_player].is_host == 1) {
        connecting_timer_proc = (int)repeat_connection_question;
        connecting_timer_id = SetTimer(0, 1, 0x7d0, connecting_timer_proc);
        goto done;
    }
done:
    ;
}
