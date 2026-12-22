// MATCH: exact
// Oracle function at virtual address 0x00411980.

extern int main_window;
void FUN_004119f0();
void leave_network_game();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void __stdcall FUN_00411980(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004119f0();
    leave_network_game();
    DestroyWindow(main_window);
}
