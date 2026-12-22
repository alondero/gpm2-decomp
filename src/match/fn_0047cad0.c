// MATCH: exact
// Oracle function at virtual address 0x0047cad0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char races_in_season;
extern short race_index;
extern char DAT_0069ee10;
extern char DAT_0069ee24;
extern char DAT_0069ee74;
extern char DAT_0069ee88;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00718698;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);

void draw_merchandise_income(int redraw)
{
    unsigned int mm_6;
    int g;
    int the_text;
    int text_2;
    int this_amount;
    int i;

    this_amount = 0;
    for (i = 0; i < 0x14; i = i + 1) {
        if ((unsigned char)(&DAT_0069ee10)[player_team * 0xe78 + i] < 0x1a) {
            mm_6 = (unsigned int)races_in_season - (int)race_index;
            if ((int)(unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + i] > (int)mm_6) {
            }
            else {
                mm_6 = (unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + i];
            }
            this_amount = ((unsigned int *)(&DAT_0069ee24 + player_team * 0xe78))[i] /
                (unsigned int)(unsigned char)(&DAT_0069ee88)[player_team * 0xe78 + i] * mm_6 + this_amount;
        }
    }
    if (redraw != 0) {
        restore_area(0x14, 0x19a, 0x15e, 0x20);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18cf, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    g = draw_text(text_2, 0x14, 0x19a, 0);
    text_colour = 0xb;
    g = draw_money(&DAT_00718698, this_amount, g + 4, 0x19a, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18d0, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x14, 0x1aa, 0);
    if (redraw != 0) {
        show_area(0x14, 0x19a, 0x15e, 0x20);
    }
}
