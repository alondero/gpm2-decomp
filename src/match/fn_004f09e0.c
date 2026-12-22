// MATCH: exact
// Oracle function at virtual address 0x004f07e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004f09e0(unsigned int param_1, unsigned int param_2, int param_3)
{
    struct {
        char *high_message;
        char *high_title;
        char *low_message;
        char *low_title;
    } local;

    if (param_3 < 0x10) {
        LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
        local.low_title = &title_buffer;
        LoadStringA(app_instance, 0x3aab, &text_buffer, 0xff);
        local.low_message = &text_buffer;
        show_message(main_window, local.low_message, local.low_title, 0);
    }
    else {
        if (0x30 < param_3) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            local.high_title = &title_buffer;
            LoadStringA(app_instance, 0x270c, &text_buffer, 0xff);
            local.high_message = &text_buffer;
            show_message(main_window, local.high_message, local.high_title, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
