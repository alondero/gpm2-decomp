// MATCH: exact
// Oracle function at virtual address 0x005232f0.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);
__declspec(dllimport) int __stdcall GetSubMenu(int, int);
__declspec(dllimport) int __stdcall EnableMenuItem(int, int, int);

void disable_race_menus()
{
    int pp;
    int mm;

    pp = GetSystemMenu(main_window, 0);
    mm = GetSubMenu(pp, 7);
    EnableMenuItem(mm, 0x9c4b, 1);
    EnableMenuItem(mm, 0x9c4c, 1);
    EnableMenuItem(mm, 0x9c4d, 1);
    mm = GetSubMenu(pp, 8);
    EnableMenuItem(mm, 0x9c4f, 1);
    EnableMenuItem(mm, 0x9c5f, 1);
}
