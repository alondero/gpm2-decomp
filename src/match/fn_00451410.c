// MATCH: exact
// Oracle function at virtual address 0x00451410.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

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
    struct {
        int hidden;
        int width;
        int oldcolor;
        char buffer[100];
    } local_70;

    local_70.oldcolor = text_colour;
    LoadStringA(app_instance, icon_label + 0x2580, &text_buffer, 0xff);
    local_70.hidden = (int)&text_buffer;
    strcpy(local_70.buffer, local_70.hidden);
    local_70.width = text_width(local_70.buffer, 0) + 10;
    save_or_restore_area(icon_label_x, icon_label_y + 0x14, local_70.width + 2, 0x1e, 1);
    shade_area(icon_label_x, icon_label_y + 0x14, local_70.width, 0x12, 0);
    draw_bevel(icon_label_x, icon_label_y + 0x14, local_70.width + icon_label_x - 1, icon_label_y + 0x25, 10, 10,
        0);
    text_colour = 10;
    draw_text(local_70.buffer, icon_label_x + 5, icon_label_y + 0x16, 0);
    show_area(icon_label_x, icon_label_y + 0x14, local_70.width, 0x14);
    icon_label_is_shown = 1;
    KillTimer(main_window, 0xc);
}
