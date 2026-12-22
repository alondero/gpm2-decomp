// MATCH: exact
// Oracle function at virtual address 0x004d7af0.

extern short player_team;
extern int page_choice_3;
void draw_page_background();
void FUN_004d85a0();

void FUN_004d7af0()
{
    draw_page_background(0x1d);
    FUN_004d85a0(player_team, page_choice_3);
}
