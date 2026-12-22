// MATCH: exact
// Oracle function at virtual address 0x0040f750.

extern char small_pictures[];
extern unsigned char DAT_0071540c;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void draw_old_tick(void)
{
    int x;

    return;
    x = 0x1e;
    restore_area(x, 0x172, 0x14, 0x14);
    draw_picture(DAT_0071540c == 0 ? 0 : 1, x, 0x172, 0x14, 0x14, (int)small_pictures);
    show_area(x, 0x172, 0x14, 0x14);
}
