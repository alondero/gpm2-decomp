// MATCH: exact
// Oracle function at virtual address 0x00406da0.

extern char panel_text[];
int strcpy();
void draw_panel_control();

void FUN_00406da0(int control, int text)
{
    strcpy(&panel_text[control * 50], text);
    draw_panel_control(control, 0);
}
