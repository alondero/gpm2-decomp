// MATCH: exact
// Oracle function at virtual address 0x0040ada0.

extern unsigned short DAT_006ba6e8;
extern unsigned short DAT_006ba6ea;
extern unsigned short DAT_006ba6ec;
extern unsigned short DAT_006ba6ee;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);

void save_menu_area(int x, int y, int right, int bottom)
{
    save_or_restore_area(x, y, right - x, bottom - y, 1);
    DAT_006ba6e8 = (short)x;
    DAT_006ba6ec = (short)right;
    DAT_006ba6ea = (short)y;
    DAT_006ba6ee = (short)bottom;
}
