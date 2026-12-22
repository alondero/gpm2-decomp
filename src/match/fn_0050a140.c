// MATCH: exact
// Oracle function at virtual address 0x0050a140.

extern char modal_text[];
extern int modal_dialog_proc;
extern int DAT_0056c744;
extern int link_window;
extern int link_instance;
extern char modal_title[];
extern int main_window;
int FUN_0050a1d0();
int strcpy();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_0050a140(int text, int text_2)
{
    int aa[2];

    aa[0] = link_window;
    aa[1] = link_instance;
    if (DAT_0056c744 != 0) {
    } else {
        strcpy(modal_text, text);
        strcpy(modal_title, text_2);
        modal_dialog_proc = (int)FUN_0050a1d0;
        DialogBoxParamA(aa[1], 0x88, main_window, modal_dialog_proc, 0);
        DAT_0056c744 = 0;
    }
}
