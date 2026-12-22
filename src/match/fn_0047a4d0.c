// MATCH: exact
// Oracle function at virtual address 0x0047a4d0.

extern unsigned char offered_zone;
extern int graphics_buffer;
extern char sponsor_zone_x[];
extern char sponsor_zone_y[];
extern char sponsor_zone_width[];
extern char sponsor_zone_height[];
extern unsigned char sponsor_zone_blink;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void blink_sponsor_zone(int redraw)
{
    if (sponsor_zone_blink != 0) {
        draw_picture(0, *(int *)(sponsor_zone_x + offered_zone * 4), *(int *)(sponsor_zone_y + offered_zone * 4), *(int *)(sponsor_zone_width + offered_zone * 4), *(int *)(sponsor_zone_height + offered_zone * 4), graphics_buffer + 0x4e20);
        sponsor_zone_blink = 0;
    }
    else {
        restore_area(*(int *)(sponsor_zone_x + offered_zone * 4), *(int *)(sponsor_zone_y + offered_zone * 4), *(int *)(sponsor_zone_width + offered_zone * 4), *(int *)(sponsor_zone_height + offered_zone * 4));
        sponsor_zone_blink = 1;
    }
    if (redraw != 0) {
        show_area(*(int *)(sponsor_zone_x + offered_zone * 4), *(int *)(sponsor_zone_y + offered_zone * 4), *(int *)(sponsor_zone_width + offered_zone * 4), *(int *)(sponsor_zone_height + offered_zone * 4));
    }
}
