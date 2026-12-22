// MATCH: exact
// Oracle function at virtual address 0x0043fe10.

int draw_page_background(char param_1);
int draw_panel_title(int param_1);
int FUN_0043fe60(unsigned int param_1, int param_2);

void draw_driver_nationality_panel(void)
{
    int local_8;

    draw_page_background(99);
    draw_panel_title(1);
    for (local_8 = 0; local_8 < 0x18; local_8 = local_8 + 1) {
        FUN_0043fe60(local_8, 0);
    }
}
