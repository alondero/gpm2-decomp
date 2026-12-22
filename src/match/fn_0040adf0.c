// MATCH: exact
// Oracle function at virtual address 0x0040adf0.

extern short DAT_006ba6e8;
extern short DAT_006ba6ea;
extern short DAT_006ba6ec;
extern short DAT_006ba6ee;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);

void restore_menu_area(void)
{
    if (DAT_006ba6e8 >= 0) {
        save_or_restore_area((int)DAT_006ba6e8, (int)DAT_006ba6ea, (int)DAT_006ba6ec - (int)DAT_006ba6e8,
            (int)DAT_006ba6ee - (int)DAT_006ba6ea, 2);
    }
}
