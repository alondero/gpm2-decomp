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
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_page_background(char param_1);

void draw_teams_podium_page(void)
{
    struct {
        int ss;
        int ff;
        int vv;
        int yy;
        int x3;
        int x2;
        int x1;
    } s;
    s.x1 = 0x7e;
    s.x2 = 0x122;
    s.x3 = 0x1c2;
    draw_page_background(0x49);
    text_colour = 0xb;
    s.yy = 0x14f;
    LoadStringA(app_instance, 0x22fa, &text_buffer, 0xff);
    s.vv = (int)&text_buffer;
    draw_centred_text(s.vv, s.x2, s.yy, 4);
    if (teams[race_results[0].team].control == 1) {
        text_colour = 0xe0;
    }
    else {
        text_colour = 0xb;
    }
    draw_centred_text(&team_names + (unsigned int)teams[race_results[0].team].name * 0x14, s.x2, s.yy + 0x12,
        4);
    draw_picture(teams[race_results[0].team].livery, s.x2 - 0x36, 0x18b, 0x80, 0x1e, graphics_buffer);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2391, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    draw_centred_text(s.ff, s.x1, 0x173, 4);
    LoadStringA(app_instance, 0x2392, &text_buffer, 0xff);
    s.ss = (int)&text_buffer;
    draw_centred_text(s.ss, s.x3, 0x182, 4);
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
