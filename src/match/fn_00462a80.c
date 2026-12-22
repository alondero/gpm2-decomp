// MATCH: exact
// Oracle function at virtual address 0x00462a80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned short current_year;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int draw_designers_split(int redraw);
int sprintf();

void draw_car_design_page(void)
{
    int format;
    int format_2;
    int this_format;
    char this_text [100];
    int local_8;

    local_8 = (short)current_year + 1;
    draw_page_background(0x43);
    if (teams[player_team].chassis_year < current_year) {
        local_8 = local_8 - 1;
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1d7e, &text_buffer, 0xff);
    format = (int)&text_buffer;
    sprintf(this_text, format, local_8);
    draw_text(this_text, 0x14, 0x37, 6);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1d7f, &text_buffer, 0xff);
    this_format = (int)&text_buffer;
    sprintf(this_text, this_format, local_8);
    draw_text(this_text, 0x14, 0x47, 0);
    LoadStringA(app_instance, 0x1d81, &text_buffer, 0xff);
    format_2 = (int)&text_buffer;
    sprintf(this_text, format_2, local_8,
        ((int)teams[player_team].chassis_percent < 100 ? (int)teams[player_team].chassis_percent : 100) > 0 ?
        ((int)teams[player_team].chassis_percent < 100 ? (int)teams[player_team].chassis_percent : 100) : 0);
    draw_text(this_text, 0x14, 0x92, 0);
    draw_designers_split(0);
}
