// MATCH: exact
// Oracle function at virtual address 0x00508210.

extern int connecting_timer_proc;
extern int connecting_timer_id;
void ask_other_players();
void FUN_00508270(int, int *);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void __stdcall FUN_00508210(int param_1, int param_2, int param_3, int param_4)
{
    int aa[6];

    KillTimer(0, connecting_timer_id);
    aa[4] = 1;
    ask_other_players(0xfe, 0, aa, FUN_00508270);
    connecting_timer_id = SetTimer(0, 1, 0x7d0, connecting_timer_proc);
}
