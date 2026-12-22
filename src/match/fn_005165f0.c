// MATCH: exact
// Oracle function at virtual address 0x005165f0.

#include "car.h"

extern short race_team;
extern short focus_car;
extern short race_seat;
extern int page_choice_3;
extern char text_buffer[];
extern int app_instance;
void dim_control();
void send_packet();
void open_notice();
void stop_notice_timer();
void load_race_pictures();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void wait_to_enter_race(void)
{
    int text;

    focus_car = page_choice_3;
    race_team = cars[page_choice_3].team;
    race_seat = cars[page_choice_3].seat;
    load_race_pictures();
    dim_control(1, 1);
    LoadStringA(app_instance, 0x3b21, (int)text_buffer, 0xff);
    text = (int)text_buffer;
    open_notice(text, 1, 0);
    stop_notice_timer();
    send_packet(0x37, 0, 0xfc, 0, &focus_car, 2);
    return;
}
