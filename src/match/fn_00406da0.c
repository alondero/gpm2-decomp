// MATCH: exact
// Oracle function at virtual address 0x00406da0.

extern char panel_text[];
int strcpy();
void draw_panel_control();

void FUN_00406da0(int param_1, int param_2)
{
    strcpy(&panel_text[param_1 * 50], param_2);
    draw_panel_control(param_1, 0);
}
