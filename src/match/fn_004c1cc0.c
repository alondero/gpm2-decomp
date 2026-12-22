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
int find_engineer(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004c1cc0(int param_1, int param_2)
{
    char *pcVar3;
    char *pcVar4;

    if (param_2 < teams[param_1].engineering.available) {
        teams[param_1].engineering.available = teams[param_1].engineering.available - param_2;
    }
    else {
        LoadStringA(app_instance, 0x1b03, &title_buffer, 0xff);
        pcVar3 = &title_buffer;
        LoadStringA(app_instance, 0x1b02, &text_buffer, 0xff);
        pcVar4 = &text_buffer;
        show_message(main_window, pcVar4, pcVar3, 0);
        teams[param_1].field_628++;

        if (teams[param_1].field_628 == 25) {
            if (0 < engineers[find_engineer(param_1)].morale) {
                (engineers[find_engineer(param_1)].morale)--;
            }
        }
        return 0;
    }
    return 1;
}
