// MATCH: exact
// Oracle function at virtual address 0x0044d190.

extern int link_window;
extern int link_instance;
void set_cursor();
void FUN_00402aa0();
int link_teams_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_link_teams_dialog()
{
    int pp;

    set_cursor(0x7f00);
    FUN_00402aa0();
    pp = (int)link_teams_dialog;
    DialogBoxParamA(link_instance, 0x68, link_window, pp, 0);
}
