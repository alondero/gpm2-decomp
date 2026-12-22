// MATCH: exact
// Oracle function at virtual address 0x004f93c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen

extern unsigned char DAT_0058aa20;
extern unsigned int DAT_0058aa38;
extern unsigned int DAT_0058aa44;
extern unsigned int DAT_0058aa48;
extern char s_X_Y____d__d_0071b558[];
int sprintf();
int strlen();

void FUN_004f93c0(HDC param_1)
{
    struct {
        TEXTMETRICA metrics;
        RECT client;
        RECT window;
        char text[200];
    } frame;

    if ((DAT_0058aa20 & 0x20) == 0x20) {
        GetClientRect(DAT_0058aa38, &frame.client);
        GetWindowRect(DAT_0058aa38, &frame.window);
        GetTextMetricsA(param_1, &frame.metrics);
        sprintf(frame.text, s_X_Y____d__d_0071b558, DAT_0058aa44 - frame.window.left, DAT_0058aa48 - frame.window.top);
        SetBkColor(param_1, 0xaaaaaa);
        frame.client.top = frame.client.bottom - (frame.metrics.tmHeight + 1);
        ExtTextOutA(param_1, 2, frame.client.top, 2, &frame.client, frame.text, strlen(frame.text), 0);
    }
}
