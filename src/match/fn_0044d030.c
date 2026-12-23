// MATCH: exact
// Oracle function at virtual address 0x0044d030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network.h"
#include "team.h"

extern int network_player;
extern char link_team_player;
extern unsigned char team_names;

void list_link_teams(HWND handle)
{
    int team_k;
    WPARAM the_wparam;
    int local_10;

    SendMessageA(handle, 0x14b, 0, 0);
    the_wparam = 0;
    for (team_k = 0; team_k < 0xd; team_k = team_k + 1) {
        if (((unsigned char)(&link_team_player)[0 + team_k] >= 100) || ((unsigned char)(&link_team_player)[0 + team_k] == network_player)) {
            local_10 = SendMessageA(handle, 0x143, 0,
                (LPARAM)(&team_names + (unsigned int)teams[team_k].name * 0x14));
            SendMessageA(handle, 0x151, the_wparam, team_k);
            the_wparam = the_wparam + 1;
            if ((unsigned char)(&link_team_player)[team_k] == network_player) {
                link_players[network_player].team = (unsigned char)team_k;
            }
        }
    }
    SendMessageA(handle, 0x14d, 0xffffffff,
        (LPARAM)(&team_names +
        (unsigned int)teams[(unsigned int)link_players[network_player].team].name * 0x14
        ));
}
