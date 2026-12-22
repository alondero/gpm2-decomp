// MATCH: exact
// Oracle function at virtual address 0x004ebdf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "team.h"

extern char team_names;
extern char text_buffer;
extern char text_colour;
extern int graphics_buffer;
extern int app_instance;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);

void draw_teams_podium_page(void)
{
    int x3_3;
    int x2_3;
    int text_2;
    int x1_3;
    int text_3;
    int the_text;
    int i;
    x1_3 = 0x7e;
    x2_3 = 0x122;
    x3_3 = 0x1c2;
    draw_page_background(0x49);
    text_colour = 0xb;
    i = 0x14f;
    LoadStringA(app_instance, 0x22fa, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_centred_text(the_text, x2_3, i, 4);
    if (teams[race_results[0].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[0].team].name * 0x14, x2_3, i + 0x12,
        4);
    draw_picture(teams[race_results[0].team].livery, x2_3 - 0x36, 0x18b, 0x80, 0x1e, graphics_buffer);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2391, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_centred_text(text_2, x1_3, 0x173, 4);
    LoadStringA(app_instance, 0x2392, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_centred_text(text_3, x3_3, 0x182, 4);
    if (teams[race_results[1].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[1].team].name * 0x14, x1_3, 0x185, 4
        );
    draw_picture(teams[race_results[1].team].livery, x1_3 - 0x36, 0x1a9, 0x80, 0x1e, graphics_buffer);
    if (teams[race_results[2].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[2].team].name * 0x14, x3_3, 0x194,
        4);
    draw_picture(teams[race_results[2].team].livery, x3_3 - 0x36, 0x1a9, 0x80, 0x1e, graphics_buffer);
}
