// MATCH: exact
// Oracle function at virtual address 0x0044d190.

extern int link_window;
extern int link_instance;
void set_cursor();
void allow_timer_calls();
int link_teams_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_link_teams_dialog()
{
    int dialog_procedure;

    set_cursor(0x7f00);
    allow_timer_calls();
    dialog_procedure = (int)link_teams_dialog;
    DialogBoxParamA(link_instance, 0x68, link_window, dialog_procedure, 0);
}
