// MATCH: exact
// Oracle function at virtual address 0x004654a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"

extern short page_context;
extern char text_buffer;
extern short player_team;
extern int app_instance;
int draw_cash(int team);
int draw_title_text(unsigned int text);
int sprintf();

void draw_page_title(void)
{
    char this_text[200];
    char *the_title5;
    char *the_title7;

    if (page_context == 5) {
        LoadStringA(app_instance, 0x2406, &text_buffer, 0xff);
        the_title5 = &text_buffer;
        draw_title_text(the_title5);
    }
    else if (page_context == 7) {
        LoadStringA(app_instance, 0x2700, &text_buffer, 0xff);
        the_title7 = &text_buffer;
        sprintf(this_text, the_title7, session_track.name);
        draw_title_text(this_text);
        draw_cash((int)player_team);
    }
}
