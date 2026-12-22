// MATCH: exact
// Oracle function at virtual address 0x004505d0.

extern int main_window;
extern char ui_mode;
extern int DAT_006be6f4;
extern int DAT_00695f04;
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_004505d0()
{
    SetTimer(main_window, 0xa, 0x1f4, 0);
    if (ui_mode == 0xa) {
        (*(void (*)())DAT_006be6f4)();
    } else {
        (*(void (*)())DAT_00695f04)();
    }
}
