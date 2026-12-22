// MATCH: exact
// Oracle function at virtual address 0x00503700.

extern int main_window;
extern int app_instance;
int FUN_005037c0();
int FUN_005039c0();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void FUN_00503700(int mode)
{
    int callback;

    switch (mode) {
    case 1:
        callback = (int)FUN_005039c0;
        DialogBoxParamA(app_instance, 0x70, main_window, callback, mode);
        break;
    case 0x63:
        callback = (int)FUN_005039c0;
        DialogBoxParamA(app_instance, 0x87, main_window, callback, mode);
        break;
    case 2:
        callback = (int)FUN_005037c0;
        DialogBoxParamA(app_instance, 0x86, main_window, callback, mode);
        break;
    }
}
