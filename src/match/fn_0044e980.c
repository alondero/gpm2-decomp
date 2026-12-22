// MATCH: exact
// Oracle function at virtual address 0x0044e980.

extern int control_count;
extern char DAT_00692f70[];
void add_hotspot();

void add_press_hotspot(int value, int x, int y, int width, int height)
{
    add_hotspot(value, x, y, width, height);
    *(int *)&DAT_00692f70[(control_count - 1) * 64] = 9;
}
