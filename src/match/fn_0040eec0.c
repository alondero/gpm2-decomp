// MATCH: exact
// Oracle function at virtual address 0x0040eec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_1;
extern unsigned char DAT_006ba680;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned int icon_bar_pictures;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_0040eec0(int param_1, int redraw)
{
    int text;

    if (redraw != 0) {
        shade_box((param_1 / 0xe) * 0xc3 + 0x4e, (param_1 % 0xe) * 0x14 + 0x42, 0x8c, 0x14, 0x700);
    }
    draw_picture((unsigned int)(unsigned char)(&DAT_006ba680)[param_1 * 2] * 2 + 1, (param_1 / 0xe) * 0xc3 + 0x1e,
        (param_1 % 0xe) * 0x14 + 0x42, 0x14, 0x14, icon_bar_pictures);
    if (page_choice_1 == param_1) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    LoadStringA(app_instance, (unsigned char)(&DAT_006ba680)[param_1 * 2] + 0x2580, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_text(text, (param_1 / 0xe) * 0xc3 + 0x4e, (param_1 % 0xe) * 0x14 + 0x42, 0);
    if (redraw != 0) {
        show_area((param_1 / 0xe) * 0xc3 + 0x1e, (param_1 % 0xe) * 0x14 + 0x42, 0xc3, 0x14);
    }
}
