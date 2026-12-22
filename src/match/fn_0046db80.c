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
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
unsigned char * FUN_004a63b0(unsigned int param_1);
int sprintf();

unsigned int FUN_0046db80(int param_1, int param_2, unsigned int param_3)
{
    struct {
        char *body3;
        char *title3;
        char *title2;
        char *format;
        char *second;
        char *first;
        char local_cc[200];
    } s;

    if (teams[param_1].mechanics.available < param_2) {
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        s.first = &title_buffer;
        LoadStringA(app_instance, 0x26f9, &text_buffer, 0xff);
        s.second = &text_buffer;
        FUN_0044d760(main_window, s.second, s.first, 0);
    }
    else if (teams[param_1].cash < param_3) {
        LoadStringA(app_instance, 0x26fb, &text_buffer, 0xff);
        s.format = &text_buffer;
        sprintf(s.local_cc, s.format, FUN_004a6370(param_3), FUN_004a63b0(teams[param_1].cash));
        LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
        s.title2 = &title_buffer;
        FUN_0044d760(main_window, s.local_cc, s.title2, 0);
    }
    else {
        if ((param_3 == 0) || (param_2 == 0)) {
            LoadStringA(app_instance, 0x26fa, &title_buffer, 0xff);
            s.title3 = &title_buffer;
            LoadStringA(app_instance, 0x26fd, &text_buffer, 0xff);
            s.body3 = &text_buffer;
            FUN_0044d760(main_window, s.body3, s.title3, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
