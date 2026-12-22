// MATCH: exact
// Oracle function at virtual address 0x004f2c30.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer;
extern unsigned char panel_text;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned char * money_text(unsigned int amount);
unsigned int security_price(int supplier, int races);
int atoi();
int sprintf();

void draw_security_price(int redraw)
{
    char the_buffer[232];
    int value_2;
    int the_hidden;

    if (redraw != 0) {
        shade_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10, 0x700);
    }
    value_2 = security_price(page_choice_2, atoi(&(&panel_text)[200]));
    LoadStringA(app_instance, 0x3aa7, &text_buffer, 0xff);
    the_hidden = (int)&text_buffer;
    sprintf(the_buffer, the_hidden, money_text(value_2));
    draw_panel_text(the_buffer, 0x12, 0xab, 0, 0xdc);
    if (redraw != 0) {
        show_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10);
    }
}
