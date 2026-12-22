// MATCH: exact
// Oracle function at virtual address 0x004ee0c0.

#define WIN32_LEAN_AND_MEAN
#define WinGBitBlt WinGBitBlt_hidden
#define WinGStretchBlt WinGStretchBlt_hidden
#include <windows.h>
#undef WinGBitBlt
#undef WinGStretchBlt

extern int movie_dc;
extern int DAT_005b04b8;
extern char DAT_005b04bc;
extern int DAT_005b04c4;
extern int movie_width;
extern int movie_height;
extern int window_dc;
extern int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
int __stdcall WinGStretchBlt(int, int, int, int, int, int, int, int, int, int);

void paint_movie(void)
{
    if (palette != 0) {
        use_palette(movie_dc, palette, 0);
    }
    if ((DAT_005b04bc & 1) == 1) {
        WinGStretchBlt(window_dc, DAT_005b04b8, DAT_005b04c4, movie_width * 2, movie_height * 2,
            movie_dc, 0, 0, movie_width, movie_height);
    }
    else {
        if ((DAT_005b04bc & 2) == 2) {
            WinGStretchBlt(window_dc, 0, 0, 0x280, 0x1cc, movie_dc, 0, 0, movie_width, movie_height);
        }
        else {
            WinGBitBlt(window_dc, DAT_005b04b8, DAT_005b04c4, movie_width, movie_height, movie_dc, 0, 0);
        }
    }
}
