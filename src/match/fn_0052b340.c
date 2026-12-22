// MATCH: exact
// Oracle function at virtual address 0x0052b340.

#include "control.h"

extern int network_player;
extern int network_mode;
extern int DAT_00589fa4;
extern short focus_car;
extern short DAT_0067d9d6;
extern short player_team;
extern int active_control;
void send_packet();
void FUN_00519760();
void FUN_0052b420();
void FUN_0052b560();
void FUN_0052bcb0();

void FUN_0052b340(void)
{
    switch (active_control) {
    case 1:
        if (network_mode != 0 && network_player + 0 == DAT_00589fa4) {
            send_packet(0x64, 0, 0xfe, 0, &player_team, 1);
        }
        focus_car = page_controls[1].value;
        if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        } else {
            FUN_00519760();
        }
        break;
    case 2:
        FUN_0052b560();
        break;
    case 3:
        FUN_0052b420(1);
        break;
    case 4:
        FUN_0052b420(-1);
        break;
    }
}
