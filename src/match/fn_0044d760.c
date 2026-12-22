// MATCH: exact
// Oracle function at virtual address 0x0044d760.

extern int network_mode;
extern int DAT_006973d4;
extern int main_window;
extern int DAT_00715000;
extern int show_message_box();
extern int show_message_window();
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);
extern int malloc();
extern int strchr();
extern int strcpy();
extern int strlen();

int show_message(int handle, int text, int title, int flags)
{
    int lparam;

    if (DAT_00715000 != 0) {
        SetWindowLongA(DAT_00715000, -4, DAT_006973d4);
        SendMessageA(DAT_00715000, 0x112, 0xf060, 0);
        DAT_00715000 = 0;
    }
    if (network_mode != 0 && ((unsigned short)flags & 0xf) == 0) {
        lparam = malloc(strlen(title) + strlen(text) + 2);
        strcpy(lparam, text);
        strcpy(strchr(lparam, 0) + 1, title);
        PostMessageA(main_window, 0x46b, 0, lparam);
        return 1;
    }
    else {
        if (((unsigned short)flags & 0xf) == 0) {
            show_message_window(text, title);
            return 1;
        }
        else {
            return show_message_box(handle, text, title, flags);
        }
    }
}
