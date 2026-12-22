// MATCH: exact
// Oracle function at virtual address 0x004efe60.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "team.h"

extern unsigned char text_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
unsigned char * money_text(unsigned int amount);
int sprintf();

int can_afford_spares(int team, int supplier)
{
    int the_address1;
    char this_text[200];
    unsigned int the_cost;
    int the_address2;

    the_cost = parts_suppliers[supplier].quality;
    the_cost = the_cost * 1000000;
    if (teams[team].cash >= the_cost) {
        return 1;
    }
    LoadStringA(app_instance, 0x2708, &text_buffer, 0xff);
    the_address1 = (int)&text_buffer;
    sprintf(this_text, the_address1, money_text(the_cost));
    LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
    the_address2 = (int)&text_buffer;
    show_message(main_window, this_text, the_address2, 0);
    return 0;
}
