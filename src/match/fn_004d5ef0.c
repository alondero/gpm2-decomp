// MATCH: exact
// Oracle function at virtual address 0x004d5ef0.

extern int DAT_0053e458;
extern int main_window;
extern int app_instance;
int cheating_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_cheating_dialog()
{
    goto done;
    DAT_0053e458 = (int)cheating_dialog;
    DialogBoxParamA(app_instance, "CHEATING", main_window, DAT_0053e458, 0);
done:
    ;
}
