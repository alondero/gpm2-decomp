// MATCH: exact
// Oracle function at virtual address 0x004066b0.

extern int panel_control_count;
extern char DAT_006e5738[];
void add_panel_hotspot();

void add_panel_hotspot_key(int value, int x, int y, int width, int height, int key)
{
    add_panel_hotspot(value, x, y, width, height);
    *(int *)&DAT_006e5738[(panel_control_count - 1) * 64] = key;
}
