// MATCH: exact
// Oracle function at virtual address 0x0042a450.

extern int panel_x;
extern int panel_width;
extern int panel_control_count;
int FUN_0042a4c0(int control, int redraw);
int FUN_0042a680(int redraw);
int draw_box(int x, int y, int width, int height, int style);

void FUN_0042a450(void)
{
    int i;

    draw_box(panel_x + 0x14, 0x41, panel_width - 0x28, 0xee, 1);
    for (i = 2; i < panel_control_count; i = i + 1) {
        FUN_0042a4c0(i, 0);
    }
    FUN_0042a680(0);
}
