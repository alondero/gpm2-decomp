// MATCH: exact
// Oracle function at virtual address 0x0047a4d0.

extern unsigned char DAT_00680395;
extern int graphics_buffer;
extern char sponsor_zone_x[];
extern char sponsor_zone_y[];
extern char sponsor_zone_width[];
extern char sponsor_zone_height[];
extern unsigned char DAT_00718148;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void blink_sponsor_zone(int redraw)
{
    if (DAT_00718148 != 0) {
        draw_picture(0, *(int *)(sponsor_zone_x + DAT_00680395 * 4), *(int *)(sponsor_zone_y + DAT_00680395 * 4), *(int *)(sponsor_zone_width + DAT_00680395 * 4), *(int *)(sponsor_zone_height + DAT_00680395 * 4), graphics_buffer + 0x4e20);
        DAT_00718148 = 0;
    }
    else {
        restore_area(*(int *)(sponsor_zone_x + DAT_00680395 * 4), *(int *)(sponsor_zone_y + DAT_00680395 * 4), *(int *)(sponsor_zone_width + DAT_00680395 * 4), *(int *)(sponsor_zone_height + DAT_00680395 * 4));
        DAT_00718148 = 1;
    }
    if (redraw != 0) {
        show_area(*(int *)(sponsor_zone_x + DAT_00680395 * 4), *(int *)(sponsor_zone_y + DAT_00680395 * 4), *(int *)(sponsor_zone_width + DAT_00680395 * 4), *(int *)(sponsor_zone_height + DAT_00680395 * 4));
    }
}
