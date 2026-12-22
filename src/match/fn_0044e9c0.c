// MATCH: exact
// Oracle function at virtual address 0x0044e9c0.

extern int control_count;
extern int page_flags;
extern char DAT_00692f70[];
void add_hotspot();

void FUN_0044e9c0(int value, int x, int y, int width, int height)
{
    add_hotspot(value, x, y, width, height);
    *(int *)&DAT_00692f70[(control_count - 1) * 64] = 0xa;
    page_flags |= 0x10;
}
