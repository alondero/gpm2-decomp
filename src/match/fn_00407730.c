// MATCH: exact
// Oracle function at virtual address 0x00407730.

extern int delayed_call;
extern int DAT_006e8ee4;
extern char ui_mode;
extern int main_window;
__declspec(dllimport) int __stdcall KillTimer(int, int);
int stop_page_timer();
int resume_page_timer();
int close_menu();

void run_delayed_call(void)
{
    KillTimer(main_window, 3);
    if (ui_mode == 2) {
        close_menu();
    }
    if (ui_mode == 10) {
        resume_page_timer();
        ((void (*)(void))DAT_006e8ee4)();
    }
    else {
        stop_page_timer();
        ((void (*)(void))delayed_call)();
    }
}
