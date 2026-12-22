// MATCH: exact
// Oracle function at virtual address 0x004f2d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004f2d90(unsigned int param_1, unsigned int param_2, int param_3)
{
    int ff;
    int ss;

    if (param_3 < 1) {
    }
    else {
        if (param_3 > 0x10) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            ff = (int)&title_buffer;
            LoadStringA(app_instance, 0x2712, &text_buffer, 0xff);
            ss = (int)&text_buffer;
            FUN_0044d760(main_window, ss, ff, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
