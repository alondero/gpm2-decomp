// MATCH: exact
// Oracle function at virtual address 0x00411980.

extern int main_window;
void stop_link_timer();
void leave_network_game();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void __stdcall exit_after_leaving(int param_1, int param_2, int param_3, int param_4)
{
    stop_link_timer();
    leave_network_game();
    DestroyWindow(main_window);
}
