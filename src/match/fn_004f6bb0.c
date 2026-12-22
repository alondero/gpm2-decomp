// MATCH: exact
// Oracle function at virtual address 0x004f6bb0.

#include "window.h"

extern int network_player;
extern int network_mode;
extern short DAT_0066d40a;
extern unsigned char session_type;
extern int current_window;
extern int FUN_004a1450();
extern int find_window();
extern int FUN_004f5fd0();
extern int FUN_004f7070();
extern int push_window();
extern int pop_window();
extern int send_race_action();

void FUN_004f6bb0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = find_window(7);
    _f.local_4 = 4;
    if (_f.local_8 != -1) {
        push_window(_f.local_8);
        if (windows[current_window].in_use != 0 && windows[current_window].handle != 0) {
            FUN_004f7070(param_1, param_2, 1);
            if (param_2 == 0) {
                FUN_004a1450();
                FUN_004f5fd0();
            }
        }
        pop_window();
    }
    if (network_mode != 0 && network_mode == 2 && network_player == 0 && (DAT_0066d40a != 0 || session_type == 5)) {
        _f.local_c = _f.local_4;
        _f.local_4--;
        if (_f.local_c == 0) {
            _f.local_4 = 4;
            send_race_action(0, param_1, 0x6a, 0, 0);
        }
    }
}
