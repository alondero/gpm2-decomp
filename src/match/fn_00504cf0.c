// MATCH: exact
// Oracle function at virtual address 0x00504cf0.

extern int link_window;
extern int network_player;
extern int network_mode;
extern int main_window;
int FUN_004119f0();
int FUN_005066c0();
int FUN_005080b0();
void FUN_0050a6f0();
__declspec(dllimport) int __stdcall KillTimer(int, int);

int leave_network_game()
{
    FUN_005066c0();
    FUN_004119f0();
    FUN_0050a6f0();
    KillTimer(link_window, 0x11);
    KillTimer(link_window, 1);
    if (network_mode == 2 && network_player != 0) {
        KillTimer(main_window, 0x1e);
    }
    FUN_005080b0();
    network_mode = 0;
    return 1;
}
