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
int find_designer(int param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004c1a30(int param_1, int param_2)
{
    struct {
        int helper;
        char *second;
        char *first;
    } frame;

    if (param_2 < teams[param_1].design.available) {
        teams[param_1].design.available = teams[param_1].design.available - param_2;
    }
    else {
        LoadStringA(app_instance, 0x1b01, &title_buffer, 0xff);
        frame.first = &title_buffer;
        LoadStringA(app_instance, 0x1b00, &text_buffer, 0xff);
        frame.second = &text_buffer;
        show_message(main_window, frame.second, frame.first, 0);
        ++teams[param_1].field_627;
        if (teams[param_1].field_627 == 25) {
            if (0 < designers[find_designer(param_1)].morale) {
                frame.helper = find_designer(param_1);
                --designers[frame.helper].morale;
            }
        }
        return 0;
    }
    return 1;
}
