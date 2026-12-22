// MATCH: exact
// Oracle function at virtual address 0x0043d6a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char text_buffer;
extern unsigned int app_instance;
int strcpy();

void currency_name(int currency, char *text)
{
    int this_text;
    int the_text;
    int text_2;

    switch (currency) {
    case 0:
        LoadStringA(app_instance, 0x1180, &text_buffer, 0xff);
        this_text = (int)&text_buffer;
        strcpy(text, this_text);
        break;
    case 1:
        LoadStringA(app_instance, 0x1181, &text_buffer, 0xff);
        text_2 = (int)&text_buffer;
        strcpy(text, text_2);
        break;
    case 2:
        LoadStringA(app_instance, 0x1182, &text_buffer, 0xff);
        the_text = (int)&text_buffer;
        strcpy(text, the_text);
        break;
    }
}
