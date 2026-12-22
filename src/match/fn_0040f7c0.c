// MATCH: exact
// Oracle function at virtual address 0x0040f7c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char text_buffer;
extern int app_instance;
int sprintf();

char * FUN_0040f7c0(int param_1, char *param_2)
{
    struct {
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;
    switch (param_1) {
    case 1:
        LoadStringA(app_instance, 0x12ce, &text_buffer, 0xff);
        s.slot0 = &text_buffer;
        sprintf(param_2, s.slot0, param_1);
        break;
    case 2:
        LoadStringA(app_instance, 0x12cf, &text_buffer, 0xff);
        s.slot1 = &text_buffer;
        sprintf(param_2, s.slot1, param_1);
        break;
    case 3:
        LoadStringA(app_instance, 0x12d0, &text_buffer, 0xff);
        s.slot2 = &text_buffer;
        sprintf(param_2, s.slot2, param_1);
        break;
    default:
        LoadStringA(app_instance, 0x12d1, &text_buffer, 0xff);
        s.slot3 = &text_buffer;
        sprintf(param_2, s.slot3, param_1);
        break;
    }
    return param_2;
}
