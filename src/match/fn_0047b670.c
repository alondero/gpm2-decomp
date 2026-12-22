// MATCH: exact
// Oracle function at virtual address 0x0047b670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char offer_races;
extern unsigned char chosen_offer;
extern unsigned char offer_sponsors;
extern unsigned char offer_amounts;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
extern unsigned char *sponsor_names;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_sponsor_offers_panel(void)
{
    unsigned int i;
    int colour_2;
    int text_3;
    int format_2;
    char text [40];

    i = 0;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x18a7, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_panel_text(text_3, 0x14, 0x1e, 0, 0xdc);
    for (; (int)i < 10; i = i + 1) {
        if ((&offer_sponsors)[i] != 0xff) {
            if (chosen_offer == i) {
                colour_2 = 100;
            }
            else {
                colour_2 = 0xb;
            }
            draw_panel_text((&sponsor_names)[(unsigned char)(&offer_sponsors)[i]], 0x14,
                i * 0x12 + 0x32, 0, colour_2);
            text_colour = colour_2;
            draw_money("", *(unsigned int *)(&offer_amounts + i * 4), panel_x + 0x82,
                i * 0x12 + 0x33 - 1 + panel_y, 0);
            LoadStringA(app_instance, 0x18a8, &text_buffer, 0xff);
            format_2 = (int)&text_buffer;
            sprintf(text, format_2, (unsigned int)(unsigned char)(&offer_races)[i]);
            draw_panel_text(text, 0xdc, i * 0x12 + 0x32, 0, colour_2);
        }
    }
}
