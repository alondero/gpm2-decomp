// MATCH: exact
// Oracle function at virtual address 0x00503290.

void FUN_00508290();
void show_link_team_selection_panel();
void show_link_play_panel();

void FUN_00503290(int param_1)
{
    FUN_00508290();
    if (param_1 != 0) {
        show_link_team_selection_panel();
    } else {
        show_link_play_panel();
    }
}
