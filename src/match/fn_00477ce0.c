// MATCH: exact
// Oracle function at virtual address 0x00477ce0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char page_background;
extern unsigned char team_bar_shown;
extern char s_td_rad_pcx_00717e70[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int sprintf();

void draw_research_menu_page(void)
{
    int the_text;
    int format_2;

    char text [100];

    load_backdrop(s_td_rad_pcx_00717e70, 0x14);
    save_screen();
    page_background = 0xff;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b38, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x1e, 0x23, 4);
    LoadStringA(app_instance, 0x1edc, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(text, format_2,
        &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
    draw_text(text, 0x1e, 0x118, 0);
    (*(unsigned char *)((char *)&team_bar_shown + 0)) = 0;
}
