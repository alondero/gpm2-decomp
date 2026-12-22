// MATCH: exact
// Oracle function at virtual address 0x004130c0.

extern int DAT_0053e044;
extern int main_window;
extern int app_instance;
int ask_file_name_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void ask_file_name()
{
    DAT_0053e044 = (int)ask_file_name_dialog;
    DialogBoxParamA(app_instance, "EditText", main_window, DAT_0053e044, 0);
}
