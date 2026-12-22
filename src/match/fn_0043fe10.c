// MATCH: exact
// Oracle function at virtual address 0x0043fe10.

int draw_page_background(char background);
int draw_panel_title(int param_1);
int FUN_0043fe60(unsigned int picture, int redraw);

void draw_driver_nationality_panel(void)
{
    int i;

    draw_page_background(99);
    draw_panel_title(1);
    for (i = 0; i < 0x18; i = i + 1) {
        FUN_0043fe60(i, 0);
    }
}
