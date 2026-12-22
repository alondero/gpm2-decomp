// MATCH: exact
// Oracle function at virtual address 0x005081b0.

#include "network.h"

extern int DAT_0055d420;
extern int DAT_0055d424;
extern int network_player;
int show_link_team_selection_panel();
void FUN_00508210();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_005081b0()
{
    show_link_team_selection_panel();
    goto done;
    if (link_players[network_player].is_host == 1) {
        DAT_0055d420 = (int)FUN_00508210;
        DAT_0055d424 = SetTimer(0, 1, 0x7d0, DAT_0055d420);
        goto done;
    }
done:
    ;
}
