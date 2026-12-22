// MATCH: exact
// Oracle function at virtual address 0x00462c10.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern char text_buffer;
extern short player_team;
extern int app_instance;
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int sprintf();

void FUN_00462c10(unsigned int redraw)
{
    struct {
        int address;
        int value;
        char buffer[100];
    } local_6c;

    local_6c.value = (int)teams[player_team].line_share[0].overall;
    draw_bar(0x14, 0x7c, 100, 0x10, 100 - teams[player_team].line_share[0].overall, 100, 4);
    LoadStringA(app_instance, 0x1d80, &text_buffer, 0xff);
    local_6c.address = (int)&text_buffer;
    sprintf(local_6c.buffer, local_6c.address, 100 - local_6c.value, local_6c.value);
    redraw_text(local_6c.buffer, 0x14, 0x69, 200, 0);
    if (redraw != 0) {
        show_area(0x14, 0x69, 200, 0x29);
    }
}
