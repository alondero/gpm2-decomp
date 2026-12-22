// MATCH: exact
// Oracle function at virtual address 0x005165f0.

#include "car.h"

extern short race_team;
extern short focus_car;
extern short DAT_0067db2c;
extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
void FUN_0044fe20();
void send_packet();
void FUN_00507d60();
void FUN_0050a6f0();
void FUN_00518b90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_005165f0(void)
{
    int pp;

    focus_car = page_choice_3;
    race_team = cars[page_choice_3].team;
    DAT_0067db2c = cars[page_choice_3].seat;
    FUN_00518b90();
    FUN_0044fe20(1, 1);
    LoadStringA(app_instance, 0x3b21, (int)text_buffer, 0xff);
    pp = (int)text_buffer;
    FUN_00507d60(pp, 1, 0);
    FUN_0050a6f0();
    send_packet(0x37, 0, 0xfc, 0, &focus_car, 2);
    return;
}
