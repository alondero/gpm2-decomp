// MATCH: exact
// Oracle function at virtual address 0x004f93c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen

extern unsigned char debug_kinds;
extern unsigned int debug_window;
extern unsigned int debug_mouse_x;
extern unsigned int debug_mouse_y;
int sprintf();
int strlen();

void draw_debug_mouse_position(HDC dc)
{
    char this_text[200];
    RECT the_window;
    RECT this_client;
    TEXTMETRICA the_metrics;

    if ((debug_kinds & 0x20) == 0x20) {
        GetClientRect(debug_window, &this_client);
        GetWindowRect(debug_window, &the_window);
        GetTextMetricsA(dc, &the_metrics);
        sprintf(this_text, "X,Y = %d,%d", debug_mouse_x - the_window.left, debug_mouse_y - the_window.top);
        SetBkColor(dc, 0xaaaaaa);
        this_client.top = this_client.bottom - (the_metrics.tmHeight + 1);
        ExtTextOutA(dc, 2, this_client.top, 2, &this_client, this_text, strlen(this_text), 0);
    }
}
