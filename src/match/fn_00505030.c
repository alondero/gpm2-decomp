// MATCH: exact
// Oracle function at virtual address 0x00505030.

#include "network_state.h"

extern char message_class_name[];
extern int message_window;
int strcpy();
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, char *, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int show_message_window(char *copy, char *title)
{
    strcpy((char *)&message_window + 4, copy);
    if (message_window != 0) {
        InvalidateRect(message_window, 0, 1);
        SetWindowTextA(message_window, title);
    } else {
        message_window = CreateWindowExA(0, message_class_name, title, 0xc40000, 0, 0, 0x190, 0x64, 0, 0, network.instance, 0);
    }
    ShowWindow(message_window, 5);
    BringWindowToTop(message_window);
    SetWindowPos(message_window, -1, 0, 0, 0, 0, 3);
    return message_window;
}
