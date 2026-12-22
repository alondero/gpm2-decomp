// MATCH: exact
// Oracle function at virtual address 0x0044e780.

extern int control_count;
extern char DAT_00692f70[];
void add_hotspot_key();

void add_menu_button_hotspot(int value, int x, int y, int width, int height, int key)
{
    add_hotspot_key(value, x, y, width, height, key);
    *(int *)&DAT_00692f70[(control_count - 1) * 64] = 0xb;
}
