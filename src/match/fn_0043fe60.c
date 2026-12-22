// MATCH: exact
// Oracle function at virtual address 0x0043fe60.

extern int DAT_0069c9a0;
extern int panel_y;
extern char text_colour;
extern int panel_x;
extern int graphics_buffer;
extern char country_names[];
extern int draw_centred_text();
extern int draw_bevel();
extern int draw_picture();
extern int shade_area();
extern int show_area();

void FUN_0043fe60(int picture, int redraw)
{
#pragma pack(push, 1)
    struct {
        int y;
        int x;
    } _f;
#pragma pack(pop)

    _f.x = picture % 4 * 0x66 + 0xf;
    _f.y = picture / 4 * 0x39 + 0x23;
    _f.x += panel_x;
    _f.y += panel_y;
    if (redraw != 0) {
        shade_area(_f.x - 3, _f.y - 3, 0x46, 0x34, 0x400);
    }
    draw_picture(picture, _f.x, _f.y, 0x40, 0x20, graphics_buffer);
    if ((DAT_0069c9a0 + 0) == picture) {
        text_colour = 0xdc;
        draw_bevel(_f.x - 1, _f.y - 1, _f.x + 0x40, _f.y + 0x20, 0xb, 0xb, 0);
        draw_bevel(_f.x - 2, _f.y - 2, _f.x + 0x41, _f.y + 0x21, 0xb, 0xb, 0);
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(*(int *)(country_names + picture * 4), _f.x + 0x20, _f.y + 0x23, 0);
    if (redraw != 0) {
        show_area(_f.x - 3, _f.y - 3, 0x46, 0x34);
    }
}
