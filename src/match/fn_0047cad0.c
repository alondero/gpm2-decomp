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

void FUN_0047cad0(int redraw)
{
    struct {
        int text;
        int text_2;
        int i;
        int x;
        unsigned int mm;
        int amount;
    } s;

    s.amount = 0;
    for (s.i = 0; s.i < 0x14; s.i = s.i + 1) {
        if ((unsigned char)(&DAT_0069ee10)[player_team * 0xe78 + s.i] < 0x1a) {
            s.mm = (unsigned int)races_in_season - (int)race_index;
            if ((int)(unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + s.i] > (int)s.mm) {
            }
            else {
                s.mm = (unsigned int)(unsigned char)(&DAT_0069ee74)[player_team * 0xe78 + s.i];
            }
            s.amount = ((unsigned int *)(&DAT_0069ee24 + player_team * 0xe78))[s.i] /
                (unsigned int)(unsigned char)(&DAT_0069ee88)[player_team * 0xe78 + s.i] * s.mm + s.amount;
        }
    }
    if (redraw != 0) {
        restore_area(0x14, 0x19a, 0x15e, 0x20);
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18cf, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    s.x = draw_text(s.text_2, 0x14, 0x19a, 0);
    text_colour = 0xb;
    s.x = draw_money(&DAT_00718698, s.amount, s.x + 4, 0x19a, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18d0, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    draw_text(s.text, 0x14, 0x1aa, 0);
    if (redraw != 0) {
        show_area(0x14, 0x19a, 0x15e, 0x20);
    }
}
