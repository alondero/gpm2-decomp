// MATCH: exact
// Oracle function at virtual address 0x004073e0.

extern int panel_control_count;
extern char DAT_006e5720[];
void add_panel_hotspot();

void add_panel_press_hotspot(int value, int x, int y, int width, int height)
{
    add_panel_hotspot(value, x, y, width, height);
    *(int *)&DAT_006e5720[(panel_control_count - 1) * 64] = 9;
}
