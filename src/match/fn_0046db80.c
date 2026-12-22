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

unsigned int FUN_0046db80(int team, int work, unsigned int amount)
{
    struct {
        char *body3;
        char *title3;
        char *title2;
        char *format;
        char *second;
        char *first;
        char text[200];
    } s;

    if (teams[team].mechanics.available < work) {
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        s.first = &title_buffer;
        LoadStringA(app_instance, 0x26f9, &text_buffer, 0xff);
        s.second = &text_buffer;
        show_message(main_window, s.second, s.first, 0);
    }
    else if (teams[team].cash < amount) {
        LoadStringA(app_instance, 0x26fb, &text_buffer, 0xff);
        s.format = &text_buffer;
        sprintf(s.text, s.format, money_text(amount), money_text_2(teams[team].cash));
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        s.title2 = &title_buffer;
        show_message(main_window, s.text, s.title2, 0);
    }
    else {
        if ((amount == 0) || (work == 0)) {
            LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
            s.title3 = &title_buffer;
            LoadStringA(app_instance, 0x26fd, &text_buffer, 0xff);
            s.body3 = &text_buffer;
            show_message(main_window, s.body3, s.title3, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
