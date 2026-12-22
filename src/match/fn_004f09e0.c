// MATCH: exact
// Oracle function at virtual address 0x004f07e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int spares_contract_length_ok(unsigned int team, unsigned int unused_supplier, int races)
{
    char *the_low_message;
    char *low_title_5;
    char *this_high_title;
    char *the_high_message;

    if (races < 0x10) {
        LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
        low_title_5 = &title_buffer;
        LoadStringA(app_instance, 0x3aab, &text_buffer, 0xff);
        the_low_message = &text_buffer;
        show_message(main_window, the_low_message, low_title_5, 0);
    }
    else {
        if (0x30 < races) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            this_high_title = &title_buffer;
            LoadStringA(app_instance, 0x270c, &text_buffer, 0xff);
            the_high_message = &text_buffer;
            show_message(main_window, the_high_message, this_high_title, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
