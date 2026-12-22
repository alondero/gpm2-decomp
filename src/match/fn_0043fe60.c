// MATCH: exact
// Oracle function at virtual address 0x0043fe60.

extern int DAT_0069c9a0;
extern int panel_y;
extern char text_colour;
extern int panel_x;
extern int graphics_buffer;
extern char country_names[];
extern int draw_centred_text();
extern int FUN_00407de0();
extern int draw_picture();
extern int FUN_00409ad0();
extern int show_area();

void FUN_0043fe60(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = param_1 % 4 * 0x66 + 0xf;
    _f.local_8 = param_1 / 4 * 0x39 + 0x23;
    _f.local_4 += panel_x;
    _f.local_8 += panel_y;
    if (param_2 != 0) {
        FUN_00409ad0(_f.local_4 - 3, _f.local_8 - 3, 0x46, 0x34, 0x400);
    }
    draw_picture(param_1, _f.local_4, _f.local_8, 0x40, 0x20, graphics_buffer);
    if ((DAT_0069c9a0 + 0) == param_1) {
        text_colour = 0xdc;
        FUN_00407de0(_f.local_4 - 1, _f.local_8 - 1, _f.local_4 + 0x40, _f.local_8 + 0x20, 0xb, 0xb, 0);
        FUN_00407de0(_f.local_4 - 2, _f.local_8 - 2, _f.local_4 + 0x41, _f.local_8 + 0x21, 0xb, 0xb, 0);
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(*(int *)(country_names + param_1 * 4), _f.local_4 + 0x20, _f.local_8 + 0x23, 0);
    if (param_2 != 0) {
        show_area(_f.local_4 - 3, _f.local_8 - 3, 0x46, 0x34);
    }
}
