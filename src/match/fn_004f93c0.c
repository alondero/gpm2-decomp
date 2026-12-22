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
extern unsigned int DAT_0058aa44;
extern unsigned int DAT_0058aa48;
extern char s_X_Y____d__d_0071b558[];
int sprintf();
int strlen();

void draw_debug_mouse_position(HDC dc)
{
    struct {
        TEXTMETRICA metrics;
        RECT client;
        RECT window;
        char text[200];
    } frame;

    if ((debug_kinds & 0x20) == 0x20) {
        GetClientRect(debug_window, &frame.client);
        GetWindowRect(debug_window, &frame.window);
        GetTextMetricsA(dc, &frame.metrics);
        sprintf(frame.text, s_X_Y____d__d_0071b558, DAT_0058aa44 - frame.window.left, DAT_0058aa48 - frame.window.top);
        SetBkColor(dc, 0xaaaaaa);
        frame.client.top = frame.client.bottom - (frame.metrics.tmHeight + 1);
        ExtTextOutA(dc, 2, frame.client.top, 2, &frame.client, frame.text, strlen(frame.text), 0);
    }
}
