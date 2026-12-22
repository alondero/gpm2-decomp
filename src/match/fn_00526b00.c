// MATCH: exact
// Oracle function at virtual address 0x00526b00.

extern short DAT_00646046;
extern int panel_y;
extern int panel_x;
extern int panel_width;
void draw_box();
void FUN_00526b70();

void draw_pick_focus_car_panel()
{
    int i;

    draw_box(panel_x + 0x12, panel_y + 0x22, panel_width - 0x24, 0xeb, 1);
    for (i = 0; i < DAT_00646046; i++) {
        FUN_00526b70(i, 0);
    }
}
