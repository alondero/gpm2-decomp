// MATCH: exact
// Oracle function at virtual address 0x004ef170.

#define WIN32_LEAN_AND_MEAN
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strchr
#undef strcpy

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int strchr();
int strcpy();

void FUN_004ef170(void)
{
    struct {
        int loaded;
        char copy[200];
        int y;
        char *newline;
        char text[200];
        char *current;
    } f;

    f.y = 400;
    LoadStringA(DAT_006f7348, 0x251c, &DAT_006dace0, 0xff);
    f.loaded = (int)&DAT_006dace0;
    strcpy(f.text, f.loaded);
    FUN_00427b70(0xf, 0x18b, 0x262, 0x37, 10);
    DAT_006dd4f8 = 0xb;
    strcpy(f.copy, f.text);
    f.current = f.text;
    do {
        f.newline = strchr(f.current, 10);
        if (f.newline != (char *)0x0) {
            *f.newline = 0;
        }
        FUN_00403d00(f.current, 0x140, f.y, 0);
        f.y = f.y + 0xf;
        if (f.newline != (char *)0x0) {
            f.current = f.newline + 1;
        }
    } while (f.newline != (char *)0x0);
}
