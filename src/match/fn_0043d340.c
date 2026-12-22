// MATCH: exact
// Oracle function at virtual address 0x0043d340.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);

void draw_customise_game_panel(void)
{
    int text;

    draw_panel_title(0);
    LoadStringA(app_instance, 0x1178, &text_buffer, 0xff);
    text = (int)&text_buffer;
    draw_panel_text(text, 0x14, 0x23, 0, 0xdc);
}
