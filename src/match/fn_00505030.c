// MATCH: exact
// Oracle function at virtual address 0x00505030.

extern int link_instance;
extern int DAT_0057b3d0;
int strcpy();
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, char *, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int show_message_window(char *copy, char *title)
{
    strcpy((char *)&DAT_0057b3d0 + 4, copy);
    if (DAT_0057b3d0 != 0) {
        InvalidateRect(DAT_0057b3d0, 0, 1);
        SetWindowTextA(DAT_0057b3d0, title);
    } else {
        DAT_0057b3d0 = CreateWindowExA(0, "CMBClass", title, 0xc40000, 0, 0, 0x190, 0x64, 0, 0, link_instance, 0);
    }
    ShowWindow(DAT_0057b3d0, 5);
    BringWindowToTop(DAT_0057b3d0);
    SetWindowPos(DAT_0057b3d0, -1, 0, 0, 0, 0, 3);
    return DAT_0057b3d0;
}
