// MATCH: exact
// Oracle function at virtual address 0x00523390. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall GetSystemMenu(int,int);
__declspec(dllimport) int __stdcall GetSubMenu(int,int);
__declspec(dllimport) int __stdcall EnableMenuItem(int,int,int);

void FUN_00523390()
{
    struct {
        int submenu;
        int menu;
    } s;

    s.menu = GetSystemMenu(DAT_006e932c,0);
    if (GetSubMenu(s.menu,8) != 0) {
        s.submenu = GetSubMenu(s.menu,7);
        EnableMenuItem(s.submenu,0x9c4b,0);
        EnableMenuItem(s.submenu,0x9c4c,0);
        EnableMenuItem(s.submenu,0x9c4d,0);
        s.submenu = GetSubMenu(s.menu,8);
        EnableMenuItem(s.submenu,0x9c4f,0);
        EnableMenuItem(s.submenu,0x9c5f,0);
    }
}
