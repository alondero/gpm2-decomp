// MATCH: exact
// Oracle function at virtual address 0x00446620.

int draw_page_background(char param_1);
int draw_panel_title(int param_1);
int FUN_00446680(unsigned int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);

void draw_select_team_panel(void)
{
    int local_8;

    local_8 = 0;
    draw_page_background(99);
    draw_panel_title(0);
    frame_controls(2, 0xe, 1);
    for (; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_00446680(local_8, 0);
    }
}
