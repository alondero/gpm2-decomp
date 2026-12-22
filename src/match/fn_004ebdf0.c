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
    struct {
        int text;
        int text_2;
        int text_3;
        int y;
        int x3;
        int x2;
        int x1;
    } s;
    s.x1 = 0x7e;
    s.x2 = 0x122;
    s.x3 = 0x1c2;
    draw_page_background(0x49);
    text_colour = 0xb;
    s.y = 0x14f;
    LoadStringA(app_instance, 0x22fa, &text_buffer, 0xff);
    s.text_3 = (int)&text_buffer;
    draw_centred_text(s.text_3, s.x2, s.y, 4);
    if (teams[race_results[0].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[0].team].name * 0x14, s.x2, s.y + 0x12,
        4);
    draw_picture(teams[race_results[0].team].livery, s.x2 - 0x36, 0x18b, 0x80, 0x1e, graphics_buffer);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2391, &text_buffer, 0xff);
    s.text_2 = (int)&text_buffer;
    draw_centred_text(s.text_2, s.x1, 0x173, 4);
    LoadStringA(app_instance, 0x2392, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    draw_centred_text(s.text, s.x3, 0x182, 4);
    if (teams[race_results[1].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[1].team].name * 0x14, s.x1, 0x185, 4
        );
    draw_picture(teams[race_results[1].team].livery, s.x1 - 0x36, 0x1a9, 0x80, 0x1e, graphics_buffer);
    if (teams[race_results[2].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[2].team].name * 0x14, s.x3, 0x194,
        4);
    draw_picture(teams[race_results[2].team].livery, s.x3 - 0x36, 0x1a9, 0x80, 0x1e, graphics_buffer);
}
