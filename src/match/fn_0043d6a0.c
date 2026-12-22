// MATCH: exact
// Oracle function at virtual address 0x0043d6a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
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
        LoadStringA(DAT_006f7348, 0x1180, &DAT_006dace0, 0xff);
        f.cache0 = (int)&DAT_006dace0;
        strcpy(param_2, f.cache0);
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x1181, &DAT_006dace0, 0xff);
        f.cache1 = (int)&DAT_006dace0;
        strcpy(param_2, f.cache1);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x1182, &DAT_006dace0, 0xff);
        f.cache2 = (int)&DAT_006dace0;
        strcpy(param_2, f.cache2);
        break;
    }
}
