// MATCH: exact
// Oracle function at virtual address 0x0040fae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned short DAT_00645ddc;
extern unsigned int framebuffer;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void recolour_screen(unsigned int name, int redraw)
{
    unsigned char *this_font;
    unsigned char this_table[256];
    int this_counter;
    int this_dead_pointer;

    this_dead_pointer = (int)this_table;
    this_font = (unsigned char *)framebuffer;
    load_file(name, this_table, 0x100);
    for (this_counter = 0; this_counter < 0x47b80; this_counter = this_counter + 1) {
        DAT_00645ddc = (unsigned short)*this_font;
        DAT_00645ddc = (unsigned short)this_table[(short)DAT_00645ddc];
        *this_font = (unsigned char)DAT_00645ddc;
        this_font = this_font + 1;
    }
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
    }
}
