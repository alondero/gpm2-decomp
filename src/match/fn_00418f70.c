// MATCH: exact
// Oracle function at virtual address 0x00418f70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c920;
extern unsigned int asking_price;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned char DAT_00715d64;
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();

void draw_termination_panel(void)
{
    char *format;
    char this_text [200];

    text_colour = 0xb;
    LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
    format = &text_buffer;
    sprintf(this_text, format, prefixed_money_text(&DAT_00715d64, asking_price), DAT_0069c920);
    draw_text(this_text, panel_x + 0x19, 100, 0);
}
