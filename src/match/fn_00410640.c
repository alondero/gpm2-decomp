// MATCH: exact
// Oracle function at virtual address 0x00410640.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
extern short current_year;
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_page_background(char background);
char * ordinal_text();
int achievement_level();
int sprintf();

void draw_best_team_vote_page(void)
{
    unsigned int local_120;
    char text_9[280];
    int this_format;
    int format_2;
    int format;
    unsigned char this_text[12];

    local_120 = 0;
    draw_page_background(0x5a);
    text_colour = 10;
    LoadStringA(app_instance, 0x241b, &text_buffer, 0xff);
    format = (int)&text_buffer;
    sprintf(text_9, format,
        &team_names + (unsigned int)teams[player_team].name * 0x14, (int)current_year
        );
    draw_centred_text(text_9, 0x140, 0x191, 8);
    if (achievement_level((int)player_team) >= 9) {
        LoadStringA(app_instance, 0x241d, &text_buffer, 0xff);
        this_format = (int)&text_buffer;
        sprintf(text_9, this_format,
            &team_names + (unsigned int)teams[player_team].name * 0x14);
    }
    else {
        LoadStringA(app_instance, 0x241c, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        sprintf(text_9, format_2,
            &team_names + (unsigned int)teams[player_team].name * 0x14,
            ordinal_text(10 - achievement_level((int)player_team), this_text));
    }
    draw_centred_text(text_9, 0x140, 0x1b2, 8);
}
