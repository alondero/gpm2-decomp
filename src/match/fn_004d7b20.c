// MATCH: exact
// Oracle function at virtual address 0x004d7b20.

#include "mail.h"

extern int unused_0;
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern short page_context;
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
extern short player_team;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_area();
extern int dim_control();
extern int undim_control();
extern int icon_bar_action();
extern int show_sponsor_deal_page();
extern int show_mail_list_page();
extern int FUN_004d8530();
extern int draw_mail_message();
extern int FUN_004de580();
extern int FUN_004de6b0();
extern int abs();

void mail_message_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = player_team;
    if (active_control == 0 && page_context != 0xa) {
        advance_game(0);
    }
    else {
        if (ui_mode == 0xa) {
            _f.local_c = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_c = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        switch (_f.local_c) {
        case 2:
            if (abs(mail[player_team][page_choice_3].kind) == 0) {
                FUN_004d8530(player_team, page_choice_3);
            }
            FUN_004de6b0(player_team);
            show_mail_list_page();
            return;
        case 1:
            mail[player_team][page_choice_3].kind = -(mail[player_team][page_choice_3].kind);
            unsaved_changes = 1;
        case 3:
            _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, 1);
            if (_f.local_8 == -1) {
                if (active_control == 1) {
                    FUN_004de6b0(player_team);
                    show_mail_list_page();
                }
            }
            else {
                page_choice_2 += 0x100;
                page_choice_3 = _f.local_8;
                draw_mail_message(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, 1);
                if (_f.local_8 == -1) {
                    dim_control(3, 1);
                }
                undim_control(4, 1);
            }
            return;
        case 4:
            _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, -1);
            if (_f.local_8 == -1) {
            }
            else {
                page_choice_2 -= 0x100;
                page_choice_3 = _f.local_8;
                draw_mail_message(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, -1);
                if (_f.local_8 == -1) {
                    dim_control(4, 1);
                }
                undim_control(3, 1);
            }
            return;
        case 5:
            show_sponsor_deal_page(*(int *)(DAT_005beb96 + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beb9a + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beb9e + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beba2 + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a));
            return;
        default:
            icon_bar_action();
            return;
        }
    }
}
