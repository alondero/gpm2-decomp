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
    char text_9[12];
    int this_text;
    int text_2;
    int text_4;
    int text_3;
    int loop_2;
    int text_6;
    int this_dead;
    int the_text;
    int text_5;

    loop_2 = 0;
    this_dead = 1;
    draw_page_background(99);
    draw_panel_title(0);
    LoadStringA(app_instance, 0x1195, &text_buffer, 0xff);
    this_text = (int)&text_buffer;
    draw_panel_text(this_text, 0x17, 0xf2, 0, 0xdc);
    LoadStringA(app_instance, 0x1196, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_panel_text(the_text, 0x17, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1197, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_panel_text(text_2, 0x49, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1198, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_panel_text(text_3, 0xba, 0x23, 0, 0xdc);
    LoadStringA(app_instance, 0x1199, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_panel_text(text_4, 0xea, 0x23, 0, 0xdc);
    for (; loop_2 < 10; loop_2 = loop_2 + 1) {
        if (loop_2 == 9) {
            strcpy(text_9, &DAT_007170c0);
        }
        else {
            sprintf(text_9, &DAT_007170c4, loop_2 + 1);
        }
        draw_panel_text(text_9, 0x1e, loop_2 * 0x12 + 0x38, 0, 0xdc);
        sprintf(text_9, &DAT_007170cc, loop_2 + 0xb);
        draw_panel_text(text_9, 0xc1, loop_2 * 0x12 + 0x38, 0, 0xdc);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x119a, &text_buffer, 0xff);
    text_5 = (int)&text_buffer;
    draw_text(text_5, 0x28, 0x139, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x3b0e, &text_buffer, 0xff);
    text_6 = (int)&text_buffer;
    draw_text(text_6, 0x28, 0x15d, 0);
}
