// MATCH: exact
// Oracle function at virtual address 0x0045fc30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "network_state.h"
#include "text.h"
#include "team.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern unsigned char session_type;
extern unsigned int page_choice_1;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
int chassis_parts_score(int team, int seat);
int send_car_setup(unsigned int target, unsigned int team, unsigned int seat);
int clear_car_report(int team, int seat);
int setup_change_work(int part, int other_part);
int mechanics_have_work(int team, int work);
unsigned int car_is_running(int car);
int sprintf();
int strcpy();

unsigned int copy_car_plans(int team, int seat, int other_team, int other_seat)
{
    int the_base;
    int ret_2;
    char text_9[200];
    int loop_2;
    int result_2;

    ret_2 = 1;
    the_base = (int)(chassis[team][seat].part);
    if ((session_type != 0) && (car_is_running(other_team * 3 + other_seat) != 0)) {
        if (other_seat == 2) {
            show_message_box(main_window, load_text(0x3baf), load_title(0x1af8), 0);
        }
        else {
            sprintf(text_9, load_text(0x3bae), other_seat + 1);
            show_message_box(main_window, text_9, load_title(0x1af8), 0);
        }
        return 0;
    }
    result_2 = setup_change_work((int)(chassis[other_team][other_seat].part), the_base);
    if (mechanics_have_work(page_choice_1, result_2) == 0) {
        show_message_box(main_window, load_text(0x3b95), load_title(0x1af8), 0);
        return 0;
    }
    else {
        chassis[other_team][other_seat].gears = *(unsigned short *)(the_base + 0x2a);
        chassis[other_team][other_seat].front_wing = *(unsigned short *)(the_base + 0x16);
        chassis[other_team][other_seat].rear_wing = *(unsigned short *)(the_base + 0x18);
        chassis[other_team][other_seat].tyre_pressure = *(unsigned short *)(the_base + 0x1a);
        chassis[other_team][other_seat].brake_balance = *(unsigned short *)(the_base + 0x2c);
        for (loop_2 = 0; loop_2 < 7; loop_2 = loop_2 + 1) {
            chassis[other_team][other_seat].gear_ratio[loop_2] =
                *(unsigned short *)(the_base + loop_2 * 2 + 0x1c);
        }
        for (loop_2 = 0; loop_2 < 4; loop_2 = loop_2 + 1) {
            *((unsigned char *)((int)chassis[other_team][other_seat].suspension) + loop_2) = *(unsigned char *)(loop_2 + the_base + 0x89);
        }
        chassis[other_team][other_seat].suspension_error = *(unsigned char *)(the_base + 0x8d);
        chassis[other_team][other_seat].centre_of_gravity = *(unsigned short *)(the_base + 0x72);
        chassis[other_team][other_seat].ballast = *(unsigned short *)(the_base + 0x76);
        chassis[other_team][other_seat].weight = chassis_parts_score(other_team, other_seat);
        if (other_team == team) {
            strcpy((char *)((int)teams[other_team].setup_name[other_seat]),
                (char *)((int)teams[other_team].setup_name[seat]));
        }
        clear_car_report(other_team, other_seat);
        if (network.mode != 0) {
            send_car_setup(0xfe, other_team, other_seat);
        }
    }
    return 1;
}
