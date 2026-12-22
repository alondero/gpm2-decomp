// MATCH: exact
// Oracle function at virtual address 0x00451410.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern unsigned int icon_label_x;
extern unsigned int icon_label_y;
extern unsigned int icon_label;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int icon_label_is_shown;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int strcpy();

void show_icon_label(void)
{
    char the_buffer[100];
    int this_oldcolor;
    int the_width;
    int the_hidden;

    this_oldcolor = text_colour;
    LoadStringA(app_instance, icon_label + 0x2580, &text_buffer, 0xff);
    the_hidden = (int)&text_buffer;
    strcpy(the_buffer, the_hidden);
    the_width = text_width(the_buffer, 0) + 10;
    save_or_restore_area(icon_label_x, icon_label_y + 0x14, the_width + 2, 0x1e, 1);
    shade_area(icon_label_x, icon_label_y + 0x14, the_width, 0x12, 0);
    draw_bevel(icon_label_x, icon_label_y + 0x14, the_width + icon_label_x - 1, icon_label_y + 0x25, 10, 10,
        0);
    text_colour = 10;
    draw_text(the_buffer, icon_label_x + 5, icon_label_y + 0x16, 0);
    show_area(icon_label_x, icon_label_y + 0x14, the_width, 0x14);
    icon_label_is_shown = 1;
    KillTimer(main_window, 0xc);
}
