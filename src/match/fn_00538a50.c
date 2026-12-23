// MATCH: exact
// Oracle function at virtual address 0x00538a50.

extern int link_window;
extern int class_instance;
int sessions_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int show_sessions_dialog()
{
    int result_a;
    int dialog_procedure;

    dialog_procedure = (int)sessions_dialog;
    result_a = DialogBoxParamA(class_instance, 0x8c, link_window, dialog_procedure, 0);
    return result_a;
}
