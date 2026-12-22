// MATCH: exact
// Oracle function at virtual address 0x0040fae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_00645ddc;
extern unsigned int framebuffer;
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0040fae0(unsigned int param_1, int param_2)
{
    struct {
        int counter;
        int dead_pointer;
        unsigned char table[256];
        unsigned char *font;
    } f;

    f.dead_pointer = (int)f.table;
    f.font = (unsigned char *)framebuffer;
    load_file(param_1, f.table, 0x100);
    for (f.counter = 0; f.counter < 0x47b80; f.counter = f.counter + 1) {
        DAT_00645ddc = (unsigned short)*f.font;
        DAT_00645ddc = (unsigned short)f.table[(short)DAT_00645ddc];
        *f.font = (unsigned char)DAT_00645ddc;
        f.font = f.font + 1;
    }
    if (param_2 != 0) {
        show_area(0, 0, 0x280, 0x1cc);
    }
}
