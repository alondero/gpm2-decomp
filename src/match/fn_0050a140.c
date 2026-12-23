// MATCH: exact
// Oracle function at virtual address 0x0050a140.

extern char modal_text[];
extern int modal_dialog_proc;
extern int modal_dialog_is_open;
extern int link_window;
extern int link_instance;
extern char modal_title[];
extern int main_window;
int modal_message_proc();
int strcpy();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_modal_message(int text, int text_2)
{
    int local_1;
    int local_2;

    local_2 = link_window;
    local_1 = link_instance;
    if (modal_dialog_is_open != 0) {
    } else {
        strcpy(modal_text, text);
        strcpy(modal_title, text_2);
        modal_dialog_proc = (int)modal_message_proc;
        DialogBoxParamA(local_1, 0x88, main_window, modal_dialog_proc, 0);
        modal_dialog_is_open = 0;
    }
}
