// MATCH: exact
// Oracle function at virtual address 0x004757c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern char s_td_rad_pcx_00717e14[];
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int load_backdrop(char *name, unsigned int flags);

void draw_old_research_page(void)
{
    int text;

    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_centred_text(text, 0x140, 0x46, 0);
    load_backdrop(s_td_rad_pcx_00717e14, 0x14);
}
