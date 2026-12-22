// MATCH: exact
// Oracle function at virtual address 0x00407bb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char team_bar_shown;
int draw_text(unsigned char *text, int x, int y, int font);
int FUN_00407c70(int team);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_00407bb0(unsigned int team, int param_2)
{
    struct {
        int string;
        int box_x;
        int width;
        int header_x;
        int saved;
    } f;

    f.saved = (int)text_colour;
    f.header_x = 0x140;
    f.box_x = 0x1f4;
    if ((unsigned char)team_bar_shown != 0) {
        text_colour = 10;
        LoadStringA(app_instance, 0x12f6, &text_buffer, 0xff);
        f.string = (int)&text_buffer;
        f.width = draw_text(f.string, f.header_x, 4, 7);
        draw_text(current_track.name, f.width + 4, 4, 7);
        FUN_00407c70(team);
        text_colour = (char)f.saved;
        if ((param_2 & 4) == 0) {
            show_area(f.box_x, 4, 0x8c, 0x14);
        }
    }
}
