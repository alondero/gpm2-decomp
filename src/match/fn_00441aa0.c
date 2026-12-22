// MATCH: exact
// Oracle function at virtual address 0x00441aa0.

extern unsigned char *PTR_s_Fair_0071cd30;
extern unsigned char *PTR_s_xxxxxxxxxx_007160f0;
extern unsigned int _DAT_00697430;
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00441aa0(int param_1, int redraw)
{
    if (redraw != 0) {
        shade_area(200, param_1 * 0x12 + 100, 100, 0x10, 0x700);
    }
    if (param_1 == _DAT_00697430) {
        draw_text((&PTR_s_xxxxxxxxxx_007160f0)[param_1], 200, param_1 * 0x12 + 100, 0);
    }
    else {
        draw_text((&PTR_s_Fair_0071cd30)[param_1], 200, param_1 * 0x12 + 100, 0);
    }
    if (redraw != 0) {
        show_area(200, param_1 * 0x12 + 100, 100, 0x10);
    }
}
