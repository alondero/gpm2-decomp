// MATCH: exact
// Oracle function at virtual address 0x0043e1b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_007170c0;
extern unsigned char DAT_007170c4;
extern unsigned char DAT_007170cc;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int draw_panel_title(int param_1);
int sprintf();
int strcpy();

void draw_winning_points_panel(void)
{
    struct {
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int loop;
        int dead;
        char text[12];
    } f;

    f.loop = 0;
    f.dead = 1;
    draw_page_background(99);
    draw_panel_title(0);
    LoadStringA(app_instance, 0x1195, &text_buffer, 0xff);
    f.text_8 = (int)&text_buffer;
    draw_panel_text(f.text_8, 0x17, 0xf2, 0, 0xdc);
    LoadStringA(app_instance, 0x1196, &text_buffer, 0xff);
    f.text_7 = (int)&text_buffer;
    draw_panel_text(f.text_7, 0x17, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_panel_text(f.text_6, 0x49, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1198, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    draw_panel_text(f.text_5, 0xba, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1199, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_panel_text(f.text_4, 0xea, 0x23, 0, 0xdc);
    for (; f.loop < 10; f.loop = f.loop + 1) {
        if (f.loop == 9) {
            strcpy(f.text, &DAT_007170c0);
        }
        else {
            sprintf(f.text, &DAT_007170c4, f.loop + 1);
        }
        draw_panel_text(f.text, 0x1e, f.loop * 0x12 + 0x38, 0, 0xdc);
        sprintf(f.text, &DAT_007170cc, f.loop + 0xb);
        draw_panel_text(f.text, 0xc1, f.loop * 0x12 + 0x38, 0, 0xdc);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x119a, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, 0x28, 0x139, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x3b0e, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x28, 0x15d, 0);
}
