// MATCH: exact
// Oracle function at virtual address 0x004c1a30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int find_designer(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int take_designers_work(int team, int param_2)
{
    char *this_second;
    char *the_first;
    int the_helper;

    if (param_2 < teams[team].design.available) {
        teams[team].design.available = teams[team].design.available - param_2;
    }
    else {
        LoadStringA(app_instance, 0x1b01, &title_buffer, 0xff);
        the_first = &title_buffer;
        LoadStringA(app_instance, 0x1b00, &text_buffer, 0xff);
        this_second = &text_buffer;
        show_message(main_window, this_second, the_first, 0);
        ++teams[team].designers_refusals;
        if (teams[team].designers_refusals == 25) {
            if (0 < designers[find_designer(team)].morale) {
                the_helper = find_designer(team);
                --designers[the_helper].morale;
            }
        }
        return 0;
    }
    return 1;
}
