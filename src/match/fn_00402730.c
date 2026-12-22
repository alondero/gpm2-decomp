// MATCH: exact
// Oracle function at virtual address 0x00402730.

#include "window.h"

extern int sound_is_playing;
extern int window_dc;
extern char text_buffer[];
extern char title_buffer[];
extern int app_instance;
extern int palette;
extern int menu_key_pressed();
extern int quit_game();
extern int run_timer();
extern int use_palette();
extern int show_message();
extern int sound_finished();
extern int play_silence();
extern int stop_movie_timer();
extern int start_movie_timer();
extern int stop_movie();
extern int paint_movie();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

int __stdcall movie_window_message(int handle, int message, int wparam, int lparam)
{
    int the_result;
    char the_paint[64];
    int text_3;
    int title_8;
    int dc_2;

    switch (message & 0xffff) {
    case 0x113:
        run_timer(wparam);
        break;
    case 0x100:
    case 0x201:
    case 0x204:
    case 0x207:
        stop_movie(1);
        break;
    case 0x3b9:
        if (wparam == 1) {
            sound_is_playing = 0;
        }
        sound_finished(lparam & 0xffff);
        break;
    case 0x112:
        if (menu_key_pressed(lparam, wparam) != 0) {
            break;
        }
        else {
            return 0;
        }
    case 0x311:
        if (wparam == handle) {
            break;
        }
    case 0x30f:
        dc_2 = GetDC(handle);
        the_result = use_palette(window_dc, palette, 0);
        ReleaseDC(handle, dc_2);
        if (the_result != 0) {
            InvalidateRect(handle, 0, 1);
        }
        return the_result;
    case 0xf:
        dc_2 = BeginPaint(handle, (int)the_paint);
        if (palette != 0) {
            use_palette(dc_2, palette, 1);
        }
        WinGBitBlt(window_dc, 0, 0, 0x280, 0x1cc, windows[0].memory_dc, 0, 0);
        paint_movie();
        EndPaint(handle, (int)the_paint);
        return 0;
    case 0x10:
        stop_movie_timer();
        LoadStringA(app_instance, 0x12ef, (int)title_buffer, 0xff);
        title_8 = (int)title_buffer;
        LoadStringA(app_instance, 0x12ee, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        if (show_message(handle, text_3, title_8, 0x31) == 1) {
            quit_game();
        }
        else {
            start_movie_timer();
        }
        return 0;
    case 2:
        play_silence();
        return 0;
    }
    return DefWindowProcA(handle, message & 0xffff, wparam, lparam);
}
