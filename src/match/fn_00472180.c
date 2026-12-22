// MATCH: exact
// Oracle function at virtual address 0x00472180.

#include "team.h"

extern char ignore_key[];
extern char draw_insurance_page[];
extern char insurance_page_action[];
extern char insurance_before;
extern char insurance_before_2;
extern char insurance_before_3;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069ec20[];
extern char DAT_0069ec24[];
extern char DAT_0069ec28[];
extern unsigned short game_options;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern char insurance_page_seen;
extern int load_file();
extern int find_driver();
extern int open_page();
extern int add_control();
extern int show_page();
extern int add_icon_bar();
extern int work_out_insurance();
extern int show_advice_panel();

void show_insurance_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int seat;
        int x;
        int x_2;
        int x_3;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x = 0x69;
    _f.x_2 = 0xb9;
    _f.x_3 = 0x110;
    _f.local_c = 0x68;
    _f.local_8 = 0x9a;
    _f.local_4 = 0xcc;
    if (insurance_page_seen == 0) {
        insurance_before = *(char *)(DAT_0069ec20 + player_team * 0xe78);
        insurance_before_2 = *(char *)(DAT_0069ec24 + player_team * 0xe78);
        insurance_before_3 = *(char *)(DAT_0069ec28 + player_team * 0xe78);
        insurance_page_seen = 1;
    }
    page_choice_1 = find_driver(player_team, 0) - 1;
    page_choice_2 = find_driver(player_team, 1) - 1;
    page_choice_3 = find_driver(player_team, 2) - 1;
    work_out_insurance(player_team);
    control_pictures = page_button_pictures;
    load_file("okadvice.edy", control_pictures, 0x2940);
    open_page((int)draw_insurance_page, (int)insurance_page_action, (int)ignore_key);
    add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (_f.seat = 0; _f.seat < 3; _f.seat++) {
        if ((teams[player_team].insurance_policy[_f.seat] & 1) != 0 && find_driver(player_team, _f.seat) != 0) {
            _f.local_20 = 2;
        }
        else {
            _f.local_20 = 0;
        }
        add_control(0, "", _f.x, *(int *)((char *)&_f.local_c + _f.seat * 4), 1, 0, 0, _f.local_20 + 0x59, 0x8000);
        if ((teams[player_team].insurance_policy[_f.seat] & 2) != 0 && find_driver(player_team, _f.seat) != 0) {
            _f.local_24 = 2;
        }
        else {
            _f.local_24 = 0;
        }
        add_control(0, "", _f.x_2, *(int *)((char *)&_f.local_c + _f.seat * 4), 1, 0, 0, _f.local_24 + 0x59, 0x8000);
        if ((teams[player_team].insurance_policy[_f.seat] & 4) != 0 && find_driver(player_team, _f.seat) != 0) {
            _f.local_28 = 2;
        }
        else {
            _f.local_28 = 0;
        }
        add_control(0, "", _f.x_3, *(int *)((char *)&_f.local_c + _f.seat * 4), 1, 0, 0, _f.local_28 + 0x59, 0x8000);
    }
    add_icon_bar();
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x24);
    }
}
