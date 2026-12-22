// MATCH: exact
// Oracle function at virtual address 0x00429170.

#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int DAT_006b7414;
extern int DAT_006b7420;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern int DAT_006b7578;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int close_panel();
extern int driver_name();
extern int load_team_drivers_page();
extern int show_illegal_car_letter_page();
extern int FUN_00429720();
extern int FUN_004297a0();
extern int FUN_00429910();
extern int FUN_0042b270();
extern int show_message();
extern int book_payment();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00429170(void)
{
#pragma pack(push, 1)
    struct {
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        char local_164[352];
        int local_4;
    } _f;
#pragma pack(pop)

    if (panel_control == 0) {
        if (FUN_00429720(DAT_006b7424) == 0) {
            FUN_004297a0();
            LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
            _f.local_170 = (int)text_buffer;
            sprintf((int)_f.local_164, _f.local_170, driver_name(DAT_006b7424));
            LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
            _f.local_174 = (int)title_buffer;
            show_message(main_window, (int)_f.local_164, _f.local_174, 0);
            close_panel(4);
            load_team_drivers_page();
            return;
        }
        if ((unsigned int)teams[player_team].cash > DAT_006b7414) {
            close_panel(4);
            switch (staff_kind) {
            case 4:
                book_payment(player_team, 0xb, DAT_006b7414);
                break;
            case 5:
                book_payment(player_team, 0xc, DAT_006b7414);
                break;
            case 6:
                book_payment(player_team, 0xd, DAT_006b7414);
                break;
            case 7:
                book_payment(player_team, 0xa, DAT_006b7414);
                break;
            case 8:
                if (page_subject != 0xe && drivers[page_choice_1].contract_races_left >= 8) {
                    DAT_006b7420 = 8;
                    DAT_006b7578 = page_choice_1;
                    show_illegal_car_letter_page(0x48);
                    return;
                }
                book_payment(player_team, 0xe, DAT_006b7414);
                break;
            }
            (teams[player_team].dismissals)++;
            FUN_00429910();
        }
        else {
            close_panel(0);
            LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
            _f.local_178 = (int)title_buffer;
            LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
            _f.local_17c = (int)text_buffer;
            show_message(main_window, _f.local_17c, _f.local_178, 0);
        }
    }
    else {
        if (panel_control == 1) {
            if (page_subject != 0xe) {
                if (FUN_00429720(DAT_006b7424) == 0) {
                    close_panel(0);
                    return;
                }
                if (drivers[DAT_006b7568].contract_races_left == drivers[DAT_006b7424].contract_races_left) {
                    _f.local_16c = drivers[DAT_006b7568].team;
                    _f.local_4 = drivers[DAT_006b7568].seat;
                    _f.local_168 = FUN_0042b270(_f.local_16c, _f.local_4);
                    if ((unsigned int)teams[_f.local_16c].cash > _f.local_168) {
                        book_payment(_f.local_16c, 0xe, _f.local_168);
                        FUN_004297a0();
                        LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
                        _f.local_180 = (int)text_buffer;
                        sprintf((int)_f.local_164, _f.local_180, driver_name(DAT_006b7424));
                        LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
                        _f.local_184 = (int)title_buffer;
                        show_message(main_window, (int)_f.local_164, _f.local_184, 0);
                    }
                    else {
                        LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
                        _f.local_188 = (int)title_buffer;
                        LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
                        _f.local_18c = (int)text_buffer;
                        show_message(main_window, _f.local_18c, _f.local_188, 0);
                    }
                }
                else {
                    close_panel(4);
                    if (drivers[DAT_006b7568].contract_races_left > drivers[DAT_006b7424].contract_races_left) {
                        show_illegal_car_letter_page(0x4a);
                    }
                    else {
                        show_illegal_car_letter_page(0x49);
                    }
                    return;
                }
            }
            close_panel(0);
        }
        else {
            close_panel(0);
        }
    }
    if (panel_control != 2) {
        load_team_drivers_page();
    }
}
