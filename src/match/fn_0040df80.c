// MATCH: exact
// Oracle function at virtual address 0x0040df80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int palette_is_black(void);

void draw_race_news_options_panel(void)
{
    char *this_slot0;
    char *this_slot3;
    char *this_slot1;
    char *this_slot2;
    int c;

    for (c = 0; c < 4; c = c + 1) {
        LoadStringA(app_instance, c + 0x21f5, &text_buffer, 0xff);
        this_slot0 = &text_buffer;
        draw_panel_text(this_slot0, 0x14, c * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    LoadStringA(app_instance, 0x12ad, &text_buffer, 0xff);
    this_slot1 = &text_buffer;
    draw_panel_text(this_slot1, 0xf7, 0x28, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12ae, &text_buffer, 0xff);
    this_slot2 = &text_buffer;
    draw_panel_text(this_slot2, 0xf7, 0x38, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12af, &text_buffer, 0xff);
    this_slot3 = &text_buffer;
    draw_panel_text(this_slot3, 0xf7, 0x48, 0, (int)text_colour);
}
