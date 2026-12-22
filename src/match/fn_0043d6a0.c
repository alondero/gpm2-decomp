// MATCH: exact
// Oracle function at virtual address 0x0043d6a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char text_buffer;
extern unsigned int app_instance;
int strcpy();

void FUN_0043d6a0(int param_1, char *text)
{
    struct {
        int text;
        int text_2;
        int text_3;
    } f;

    switch (param_1) {
    case 0:
        LoadStringA(app_instance, 0x1180, &text_buffer, 0xff);
        f.text_3 = (int)&text_buffer;
        strcpy(text, f.text_3);
        break;
    case 1:
        LoadStringA(app_instance, 0x1181, &text_buffer, 0xff);
        f.text_2 = (int)&text_buffer;
        strcpy(text, f.text_2);
        break;
    case 2:
        LoadStringA(app_instance, 0x1182, &text_buffer, 0xff);
        f.text = (int)&text_buffer;
        strcpy(text, f.text);
        break;
    }
}
