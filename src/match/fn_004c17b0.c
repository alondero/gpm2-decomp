// MATCH: exact
// Oracle function at virtual address 0x004c17b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
int find_mechanic(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004c1760(int param_1, int param_2);

unsigned int FUN_004c17b0(int param_1, int param_2)
{
    char *pcVar3;
    char *pcVar4;

    if (FUN_004c1760(param_1, param_2) == 0) {
        LoadStringA(app_instance, 0x1aff, &title_buffer, 0xff);
        pcVar3 = &title_buffer;
        LoadStringA(app_instance, 0x1afe, &text_buffer, 0xff);
        pcVar4 = &text_buffer;
        show_message(main_window, pcVar4, pcVar3, 0);
        teams[param_1].field_626++;

        if (teams[param_1].field_626 == 25) {
            if (0 < mechanics[find_mechanic(param_1)].morale) {
                (mechanics[find_mechanic(param_1)].morale)--;
            }
        }
        return 0;
    }
    else {
        teams[param_1].mechanics.available = teams[param_1].mechanics.available - param_2;
    }
    return 1;
}
