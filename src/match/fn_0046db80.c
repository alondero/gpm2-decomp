// MATCH: exact
// Oracle function at virtual address 0x0046db80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
unsigned char * money_text(unsigned int amount);
unsigned char * money_text_2(unsigned int amount);
int sprintf();

unsigned int can_refit_car(int team, int work, unsigned int amount)
{
    char *this_second;
    char text_9[200];
    char *the_format;
    char *the_first;
    char *the_body3;
    char *this_title3;
    char *this_title2;

    if (teams[team].mechanics.available < work) {
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        the_first = &title_buffer;
        LoadStringA(app_instance, 0x26f9, &text_buffer, 0xff);
        this_second = &text_buffer;
        show_message(main_window, this_second, the_first, 0);
    }
    else if (teams[team].cash < amount) {
        LoadStringA(app_instance, 0x26fb, &text_buffer, 0xff);
        the_format = &text_buffer;
        sprintf(text_9, the_format, money_text(amount), money_text_2(teams[team].cash));
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        this_title2 = &title_buffer;
        show_message(main_window, text_9, this_title2, 0);
    }
    else {
        if ((amount == 0) || (work == 0)) {
            LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
            this_title3 = &title_buffer;
            LoadStringA(app_instance, 0x26fd, &text_buffer, 0xff);
            the_body3 = &text_buffer;
            show_message(main_window, the_body3, this_title3, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
