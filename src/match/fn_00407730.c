// MATCH: exact
// Oracle function at virtual address 0x00407730.

extern int DAT_006e8ee0;
extern int DAT_006e8ee4;
extern char ui_mode;
extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);
int stop_page_timer();
int FUN_00407980();
int FUN_0040a840();

void FUN_00407730(void)
{
    KillTimer(main_window, 3);
    if (ui_mode == 2) {
        FUN_0040a840();
    }
    if (ui_mode == 10) {
        FUN_00407980();
        ((void (*)(void))DAT_006e8ee4)();
    }
    else {
        stop_page_timer();
        ((void (*)(void))DAT_006e8ee0)();
    }
}
