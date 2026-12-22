// MATCH: exact
// Oracle function at virtual address 0x00463a80.

#include "control.h"
#include "team.h"

extern char DAT_00459110[];
extern char DAT_00464030[];
extern char DAT_00475710[];
extern unsigned char DAT_006909da;
extern char DAT_00692f9c[];
extern int page_draw;
extern int page_choice_1;
extern int page_choice_3;
extern char team_names[];
extern char DAT_006b2250[];
extern int DAT_006b7414;
extern int panel_handler;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char panel_text[];
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_00715f80[];
extern int active_control;
extern char DAT_00717ad8[];
extern int draw_text();
extern int show_panel();
extern int close_panel();
extern int refresh_panel();
extern int show_message();
extern int enable_control();
extern int FUN_00463ea0();
extern int FUN_00464470();
extern int FUN_004644d0();
extern int book_payment();
extern int FUN_00476d50();
extern int prefixed_money_text();
extern int send_mail();
extern int FUN_004e5950();
extern int FUN_004e80b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_00463a80(void)
{
#pragma pack(push, 1)
    struct {
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        close_panel(0);
        return;
    default:
        if (ui_mode == 0xa) {
            page_choice_3 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            page_choice_3 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (DAT_006909da == 1) {
            show_panel(0);
            FUN_004644d0();
            return;
        }
        if (FUN_00464470(player_team, page_choice_1, page_choice_3) == 1) {
            show_panel(4);
            if (page_draw == (int)DAT_00459110) {
                _f.local_d0 = FUN_00476d50(page_choice_1, page_choice_3 - 0x13);
            }
            else {
                _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + page_choice_3) + (page_choice_3 << 4) - 1) * 6) >> 3;
                if (page_choice_3 == 0xf) {
                    _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + page_choice_3) + (page_choice_3 << 4) - 2) * 6) >> 3;
                }
            }
            DAT_006b7414 = _f.local_d0;
            LoadStringA(app_instance, 0x1f38, (int)text_buffer, 0xff);
            _f.local_d4 = (int)text_buffer;
            sprintf((int)_f.local_cc, _f.local_d4, prefixed_money_text((int)DAT_00717ad8, DAT_006b7414));
            text_colour = 0xb;
            draw_text((int)_f.local_cc, 0xaf, 0x140, 0);
            LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
            _f.local_d8 = (int)text_buffer;
            strcpy((int)panel_text, _f.local_d8);
            panel_controls[0].key = 0x6e;
            enable_control(0, 1);
            enable_control(1, 1);
            panel_handler = (int)DAT_00464030;
            refresh_panel();
        }
        else {
            if (FUN_00463ea0(player_team) != 0) {
                close_panel(4);
                FUN_004e5950(0x28, player_team, page_choice_1);
                _f.local_4 = teams[player_team].offences * 0x61a8 + 0x186a0;
                FUN_004e5950(0x27, player_team, (unsigned int)_f.local_4 / 0x3e8);
                book_payment(player_team, 0x18, -_f.local_4);
                FUN_004e80b0(0x20, _f.local_4, (int)DAT_00475710);
            }
            else {
                LoadStringA(app_instance, 0x1f39, (int)text_buffer, 0xff);
                _f.local_dc = (int)text_buffer;
                sprintf((int)_f.local_cc, _f.local_dc, (int)(team_names + teams[page_choice_1].name * 0x14));
                LoadStringA(app_instance, 0x1ede, (int)title_buffer, 0xff);
                _f.local_e0 = (int)title_buffer;
                show_message(main_window, (int)_f.local_cc, _f.local_e0, 0);
                FUN_004e5950(0x21, page_choice_1, 0);
                send_mail(page_choice_1, 0, 8, -1);
            }
            (teams[player_team].offences)++;
        }
        return;
    }
}
