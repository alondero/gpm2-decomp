// MATCH: exact
// Oracle function at virtual address 0x0046afe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0068118c;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char DAT_006b47ac;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int page_button_pictures;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_0046afe0(int redraw)
{
    struct {
        int format;
        int sVar1;
        int iVar2;
        char text[200];
        int percent;
    } s;

    s.sVar1 = *(short *)(&DAT_006b47ac + page_choice_2 * 0x90 + page_choice_1 * 0x1b0);
    if (redraw != 0) {
        restore_area(0xf, 0x165, 0x226, 0xe);
        restore_area(0xd1, 0x17e, 0xb3, 0x10);
    }
    s.iVar2 = s.sVar1 * 100 / 128;
    s.percent = 100 - s.iVar2;
    draw_picture(0, DAT_0068118c, 0x168, 0x10, 0xc, page_button_pictures + 0x9060);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26b3, &text_buffer, 0xff);
    s.format = (int)&text_buffer;
    sprintf(s.text, s.format, s.iVar2, s.percent);
    draw_text(s.text, 0xd1, 0x17e, 0);
    if (redraw != 0) {
        show_area(0x16, 0x165, 0x230, 0x28);
    }
}
