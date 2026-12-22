// MATCH: exact
// Oracle function at virtual address 0x00441e90.

extern unsigned char DAT_0069df01;
extern unsigned char engine_names;
extern unsigned char text_colour;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int graphics_buffer;
extern unsigned char *PTR_s_xxxxxxxxxx_00716050;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_0069c8c8;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00441e90(int param_1, int param_2)
{
    struct {
        int y;
        int x;
    } f;

    f.x = DAT_006e57a4 + 3;
    f.y = param_1 * 0x12 + 0x4e;
    if (param_2 != 0) {
        FUN_00409ad0(f.x, f.y, 0xd7, 0x10, 0x700);
    }
    if (_DAT_0069c8c8 == (param_1 + 0)) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(&engine_names + param_1 * 0x14, f.x + 0x1e, f.y, 0);
    if (_DAT_0069c8c8 == (param_1 + 0)) {
        draw_text((&PTR_s_xxxxxxxxxx_007160f0)[(char)(&DAT_0069df01)[param_1 * 0x20]], f.x + 0x8c,
            f.y, 0);
    }
    else {
        draw_text((&PTR_s_xxxxxxxxxx_00716050)[(char)(&DAT_0069df01)[param_1 * 0x20]], f.x + 0x8c,
            f.y, 0);
    }
    draw_line(DAT_006e57a4, f.y + 0x10, DAT_006e57ac, f.y + 0x10, 0xe);
    draw_picture(param_1, f.x, f.y, 0x10, 0x10, graphics_buffer + 0xa000);
    if (param_2 != 0) {
        show_area(f.x, f.y, 0xd7, 0x10);
    }
}
