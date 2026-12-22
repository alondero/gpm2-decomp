// MATCH: exact
// Oracle function at virtual address 0x00448530.

extern char DAT_0069c900;
extern int main_window;
extern char DAT_0071625a;
extern int FUN_00448800();
extern int stop_time_limit();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_time_limit(void)
{
    return;
    DAT_0069c900 = 0;
    if (DAT_0071625a != 0) {
        SetTimer(main_window, 6, 0xea60, 0);
        FUN_00448800(1, 1);
    }
    else {
        stop_time_limit();
    }
}
