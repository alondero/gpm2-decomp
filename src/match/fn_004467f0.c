// MATCH: exact
// Oracle function at virtual address 0x004467f0.

#include "team.h"

extern unsigned char DAT_0069c8b8;
extern int panel_control;
extern char game_difficulty;
extern int close_panel();
extern int FUN_00444910();
extern int FUN_004449a0();
extern int show_quick_start_page();
extern int FUN_00446680();

void select_team_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int team;
        int other_team;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        _f.team = FUN_004449a0(0);
        teams[_f.team].control = 0;
        teams[DAT_0069c8b8].control = 1;
        teams[DAT_0069c8b8].difficulty = game_difficulty;
        FUN_00444910();
    case 1:
        close_panel(4);
        show_quick_start_page();
        return;
    default:
        _f.other_team = DAT_0069c8b8;
        DAT_0069c8b8 = panel_control - 2;
        if (DAT_0069c8b8 != _f.other_team) {
            FUN_00446680(_f.other_team, 1);
            FUN_00446680(DAT_0069c8b8, 1);
        }
        return;
    }
}
