// MATCH: exact
// Oracle function at virtual address 0x004c1cc0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
int find_engineer(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int take_engineers_work(int team, int param_2)
{
    char *the_title;
    char *text;

    if (param_2 < teams[team].engineering.available) {
        teams[team].engineering.available = teams[team].engineering.available - param_2;
    }
    else {
        LoadStringA(app_instance, 0x1b03, &title_buffer, 0xff);
        the_title = &title_buffer;
        LoadStringA(app_instance, 0x1b02, &text_buffer, 0xff);
        text = &text_buffer;
        show_message(main_window, text, the_title, 0);
        teams[team].engineers_refusals++;

        if (teams[team].engineers_refusals == 25) {
            if (0 < engineers[find_engineer(team)].morale) {
                (engineers[find_engineer(team)].morale)--;
            }
        }
        return 0;
    }
    return 1;
}
