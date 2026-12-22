// MATCH: exact
// Oracle function at virtual address 0x0040df80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int palette_is_black(void);

void draw_race_news_options_panel(void)
{
    struct {
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;
    int local_8;

    for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
        LoadStringA(app_instance, local_8 + 0x21f5, &text_buffer, 0xff);
        s.slot0 = &text_buffer;
        draw_panel_text(s.slot0, 0x14, local_8 * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    LoadStringA(app_instance, 0x12ad, &text_buffer, 0xff);
    s.slot1 = &text_buffer;
    draw_panel_text(s.slot1, 0xf7, 0x28, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12ae, &text_buffer, 0xff);
    s.slot2 = &text_buffer;
    draw_panel_text(s.slot2, 0xf7, 0x38, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12af, &text_buffer, 0xff);
    s.slot3 = &text_buffer;
    draw_panel_text(s.slot3, 0xf7, 0x48, 0, (int)text_colour);
}
