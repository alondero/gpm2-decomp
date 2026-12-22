// MATCH: exact
// Oracle function at virtual address 0x00476390.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717e48;
extern char DAT_00717e4c;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int unshared_line_percent(int team, int role);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_00476390(int role, int redraw)
{
    struct {
        int text;
        int text_2;
        int x;
        int width;
        char buffer[152];
    } local_a8;

    restore_area(0x28, role * 0x10 + 0x136, 0x14a, 0x10);
    text_colour = 0xdc;
    local_a8.x = role * 0x10 + 0x136;
    LoadStringA(app_instance, role + 0x17fc, &text_buffer, 0xff);
    local_a8.text_2 = (int)&text_buffer;
    local_a8.width = draw_text(local_a8.text_2, 0x28, local_a8.x, 0);
    text_colour = 0xb;
    sprintf(local_a8.buffer, &DAT_00717e48, unshared_line_percent((int)player_team, role));
    local_a8.width = draw_text(local_a8.buffer, local_a8.width + 6, local_a8.x, 0);
    text_colour = 0xdc;
    local_a8.width = draw_text(&DAT_00717e4c, local_a8.width + 2, local_a8.x, 0);
    LoadStringA(app_instance, 0x17ff, &text_buffer, 0xff);
    local_a8.text = (int)&text_buffer;
    local_a8.width = draw_text(local_a8.text, local_a8.width + 6, local_a8.x, 0);
    if (redraw != 0) {
        show_area(0x28, local_a8.x, 0x14a, 0x10);
    }
}
