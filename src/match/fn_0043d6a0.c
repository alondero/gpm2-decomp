// MATCH: exact
// Oracle function at virtual address 0x0043d6a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char text_buffer;
extern unsigned int app_instance;
int strcpy();

void FUN_0043d6a0(int param_1, char *param_2)
{
    struct {
        int cache2;
        int cache1;
        int cache0;
    } f;

    switch (param_1) {
    case 0:
        LoadStringA(app_instance, 0x1180, &text_buffer, 0xff);
        f.cache0 = (int)&text_buffer;
        strcpy(param_2, f.cache0);
        break;
    case 1:
        LoadStringA(app_instance, 0x1181, &text_buffer, 0xff);
        f.cache1 = (int)&text_buffer;
        strcpy(param_2, f.cache1);
        break;
    case 2:
        LoadStringA(app_instance, 0x1182, &text_buffer, 0xff);
        f.cache2 = (int)&text_buffer;
        strcpy(param_2, f.cache2);
        break;
    }
}
