// MATCH: exact
// Oracle function at virtual address 0x004ed5e0.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

extern unsigned int movie_dc;
extern unsigned char movie_palette_shift;
extern unsigned char movie_palette;
extern unsigned char movie_palette_green;
extern char movie_palette_red;
extern unsigned char movie_palette_reserved;
extern unsigned int window_dc;
extern unsigned int memory_dc;
extern unsigned int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void read_movie_palette(short *chunk)
{
    short *sp_a;
    int j;
    struct {
        short count;
        unsigned char _pad1[2];
    } record_2;
    unsigned char *i;
    int this_dummy;
    int the_acc;
    int run_2;

    the_acc = 0;
    i = (unsigned char *)chunk;
    sp_a = (short *)i;
    this_dummy = 0;
    record_2.count = *sp_a;
    i = i + 2;
    while (--record_2.count >= 0) {
        the_acc += *i;
        i = i + 1;
        run_2 = (unsigned int)*i;
        i = i + 1;
        if (run_2 == 0) {
            run_2 = 0x100;
        }
        for (j = 0; 0 + j < run_2; j = j + 1) {
            (&movie_palette_red)[the_acc * 4] = *i << movie_palette_shift;
            i = i + 1;
            (&movie_palette_green)[the_acc * 4] = *i << movie_palette_shift;
            i = i + 1;
            (&movie_palette)[the_acc * 4] = *i << movie_palette_shift;
            i = i + 1;
            (&movie_palette_reserved)[the_acc * 4] = 0;
            the_acc = the_acc + 1;
        }
    }
    if (palette != (HGDIOBJ)0x0) {
        DeleteObject(palette);
    }
    palette = (HGDIOBJ)set_system_colours((int)&movie_palette, 0x100);
    use_palette((HDC)movie_dc, (HPALETTE)palette, 0);
    use_palette((HDC)window_dc, (HPALETTE)palette, 0);
    WinGSetDIBColorTable(movie_dc, 0, 0x100, (int)&movie_palette);
    WinGSetDIBColorTable(memory_dc, 0, 0x100, (int)&movie_palette);
}
