// MATCH: exact
// Oracle function at virtual address 0x0040fae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_00645ddc;
extern unsigned int framebuffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void FUN_0040fae0(unsigned int name, int redraw)
{
    struct {
        int counter;
        int dead_pointer;
        unsigned char table[256];
        unsigned char *font;
    } f;

    f.dead_pointer = (int)f.table;
    f.font = (unsigned char *)framebuffer;
    load_file(name, f.table, 0x100);
    for (f.counter = 0; f.counter < 0x47b80; f.counter = f.counter + 1) {
        DAT_00645ddc = (unsigned short)*f.font;
        DAT_00645ddc = (unsigned short)f.table[(short)DAT_00645ddc];
        *f.font = (unsigned char)DAT_00645ddc;
        f.font = f.font + 1;
    }
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
    }
}
