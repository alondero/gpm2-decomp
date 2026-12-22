// MATCH: exact
// Oracle function at virtual address 0x00407840.

__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
extern int main_window;
extern int DAT_00715060;
extern int timer_periods;

void restart_timer(int slot)
{
    if (SetTimer(main_window, 1, (&timer_periods)[slot], 0) != 0) {
        DAT_00715060 = 1;
    }
    else {
        (&timer_periods)[slot] = 0;
        DAT_00715060 = 0;
    }
}
