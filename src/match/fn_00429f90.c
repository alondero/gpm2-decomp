// MATCH: exact
// Oracle function at virtual address 0x00429f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_mtcstrip_pcx_00715f44[];
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);

void draw_negotiation_strip(void)
{
    int this_old_colour;
    int text;

    this_old_colour = text_colour;
    if (page_context != 10) {
    }
    else {
        load_backdrop(s_mtcstrip_pcx_00715f44, 0x24);
        text_colour = 10;
        LoadStringA(app_instance, 0x2210, &text_buffer, 0xff);
        text = (int)&text_buffer;
        draw_centred_text(text, 300, 4, 7);
    }
}
