// MATCH: exact
// Oracle function at virtual address 0x00523390.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall GetSubMenu(int, int);
__declspec(dllimport) int __stdcall EnableMenuItem(int, int, int);

void enable_race_menus()
{
    struct {
        int submenu;
        int menu;
    } s;

    s.menu = GetSystemMenu(main_window, 0);
    if (GetSubMenu(s.menu, 8) != 0) {
        s.submenu = GetSubMenu(s.menu, 7);
        EnableMenuItem(s.submenu, 0x9c4b, 0);
        EnableMenuItem(s.submenu, 0x9c4c, 0);
        EnableMenuItem(s.submenu, 0x9c4d, 0);
        s.submenu = GetSubMenu(s.menu, 8);
        EnableMenuItem(s.submenu, 0x9c4f, 0);
        EnableMenuItem(s.submenu, 0x9c5f, 0);
    }
}
