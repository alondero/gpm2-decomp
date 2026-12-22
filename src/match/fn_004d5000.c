// MATCH: exact
// Oracle function at virtual address 0x004d5000.

extern char DAT_005c9495;
extern int DAT_0053e458;
extern int main_window;
extern int app_instance;
int edit_drivers_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, char *, int, int, int);

void edit_drivers()
{
    DAT_005c9495 = 0;
    DAT_0053e458 = (int)edit_drivers_dialog;
    DialogBoxParamA(app_instance, "DRIVER_EDIT", main_window, DAT_0053e458, 0);
}
