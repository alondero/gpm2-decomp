// MATCH: exact
// Oracle function at virtual address 0x004127b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int window_dc;
extern unsigned int framebuffer;
extern unsigned int main_window;
extern unsigned int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int set_system_colours(int colours, int count);

void fade_in_colours(int colours)
{
    unsigned char the_colours [1024];
    unsigned int c;
    int b;
    HDC dc_8;
    unsigned int screen_8;

    screen_8 = framebuffer;
    for (c = 0; c < 0x100; c = c + 1) {
        the_colours[c * 4 + 2] = 0;
        the_colours[c * 4 + 1] = 0;
        the_colours[c * 4] = 0;
        the_colours[c * 4 + 3] = 0;
    }
    dc_8 = GetDC(main_window);
    for (c = 0; c < 0x3c; c = c + 1) {
        if (palette != (HGDIOBJ)0x0) {
            DeleteObject(palette);
        }
        palette = (HGDIOBJ)set_system_colours(the_colours, 0x100);
        use_palette(window_dc, palette, 0);
        for (b = 0; b < 0x100; b = b + 1) {
            the_colours[b * 4 + 2] = the_colours[b * 4 + 2] + 5;
            if (*(unsigned char *)(colours + 2 + b * 4) < the_colours[b * 4 + 2]) {
                the_colours[b * 4 + 2] = *(unsigned char *)(colours + 2 + b * 4);
            }
            the_colours[b * 4] = the_colours[b * 4] + 5;
            if (*(unsigned char *)(colours + b * 4) < the_colours[b * 4]) {
                the_colours[b * 4] = *(unsigned char *)(colours + b * 4);
            }
            the_colours[b * 4 + 1] = the_colours[b * 4 + 1] + 5;
            if (*(unsigned char *)(colours + 1 + b * 4) < the_colours[b * 4 + 1]) {
                the_colours[b * 4 + 1] = *(unsigned char *)(colours + 1 + b * 4);
            }
            the_colours[b * 4 + 3] = 0;
        }
    }
    ReleaseDC(main_window, dc_8);
    refresh_area(0, 0, 0x280, 0x1cc);
}
