// MATCH: exact
// Oracle function at virtual address 0x00472180.

#include "team.h"

extern char ignore_key[];
extern char draw_insurance_page[];
extern char insurance_page_action[];
extern char DAT_00680398;
extern char DAT_00680399;
extern char DAT_0068039a;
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
extern char DAT_00717cd0;
extern char DAT_00717d70[];
extern char DAT_00717d74[];
extern char DAT_00717d78[];
extern char DAT_00717d7c[];
extern int load_file();
extern int find_driver();
extern int open_page();
extern int add_control();
extern int show_page();
extern int add_icon_bar();
extern int FUN_00474f00();
extern int show_advice_panel();

void show_insurance_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 0x69;
    _f.local_14 = 0xb9;
    _f.local_10 = 0x110;
    _f.local_c = 0x68;
    _f.local_8 = 0x9a;
    _f.local_4 = 0xcc;
    if (DAT_00717cd0 == 0) {
        DAT_00680398 = *(char *)(DAT_0069ec20 + player_team * 0xe78);
        DAT_00680399 = *(char *)(DAT_0069ec24 + player_team * 0xe78);
        DAT_0068039a = *(char *)(DAT_0069ec28 + player_team * 0xe78);
        DAT_00717cd0 = 1;
    }
    page_choice_1 = find_driver(player_team, 0) - 1;
    page_choice_2 = find_driver(player_team, 1) - 1;
    page_choice_3 = find_driver(player_team, 2) - 1;
    FUN_00474f00(player_team);
    control_pictures = page_button_pictures;
    load_file("okadvice.edy", control_pictures, 0x2940);
    open_page((int)draw_insurance_page, (int)insurance_page_action, (int)ignore_key);
    add_control(0, (int)DAT_00717d70, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    for (_f.local_1c = 0; _f.local_1c < 3; _f.local_1c++) {
        if ((teams[player_team].insurance_policy[_f.local_1c] & 1) != 0 && find_driver(player_team, _f.local_1c) != 0) {
            _f.local_20 = 2;
        }
        else {
            _f.local_20 = 0;
        }
        add_control(0, (int)DAT_00717d74, _f.local_18, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_20 + 0x59, 0x8000);
        if ((teams[player_team].insurance_policy[_f.local_1c] & 2) != 0 && find_driver(player_team, _f.local_1c) != 0) {
            _f.local_24 = 2;
        }
        else {
            _f.local_24 = 0;
        }
        add_control(0, (int)DAT_00717d78, _f.local_14, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_24 + 0x59, 0x8000);
        if ((teams[player_team].insurance_policy[_f.local_1c] & 4) != 0 && find_driver(player_team, _f.local_1c) != 0) {
            _f.local_28 = 2;
        }
        else {
            _f.local_28 = 0;
        }
        add_control(0, (int)DAT_00717d7c, _f.local_10, *(int *)((char *)&_f.local_c + _f.local_1c * 4), 1, 0, 0, _f.local_28 + 0x59, 0x8000);
    }
    add_icon_bar();
    show_page(0);
    if ((game_options & 8) != 0) {
        show_advice_panel(0x24);
    }
}
