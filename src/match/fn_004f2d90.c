// MATCH: exact
// Oracle function at virtual address 0x004f2d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int security_contract_length_ok(unsigned int team, unsigned int unused_supplier, int races)
{
    int the_title;
    int text;

    if (races < 1) {
    }
    else {
        if (races > 0x10) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            the_title = (int)&title_buffer;
            LoadStringA(app_instance, 0x2712, &text_buffer, 0xff);
            text = (int)&text_buffer;
            show_message(main_window, text, the_title, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
