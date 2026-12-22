// MATCH: exact
// Oracle function at virtual address 0x00463a80.

#include "team.h"

extern char DAT_00459110[];
extern char DAT_00464030[];
extern char DAT_00475710[];
extern unsigned char DAT_006909da;
extern char DAT_00692f9c[];
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char team_names[];
extern char DAT_006b2250[];
extern int DAT_006b7414;
extern int DAT_006be6f4;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char DAT_006dd500[];
extern int DAT_006e5738;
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
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_00407470();
extern int FUN_0044d760();
extern int FUN_00450270();
extern int FUN_00463ea0();
extern int FUN_00464470();
extern int FUN_004644d0();
extern int book_payment();
extern int FUN_00476d50();
extern int FUN_004a63f0();
extern int FUN_004de2e0();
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
        FUN_00406e20(0);
        return;
    default:
        if (ui_mode == 0xa) {
            DAT_0069c99c = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            DAT_0069c99c = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (DAT_006909da == 1) {
            FUN_00406770(0);
            FUN_004644d0();
            return;
        }
        if (FUN_00464470(player_team, DAT_0069c994, DAT_0069c99c) == 1) {
            FUN_00406770(4);
            if (DAT_00695f00 == (int)DAT_00459110) {
                _f.local_d0 = FUN_00476d50(DAT_0069c994, DAT_0069c99c - 0x13);
            }
            else {
                _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + DAT_0069c99c) + (DAT_0069c99c << 4) - 1) * 6) >> 3;
                if (DAT_0069c99c == 0xf) {
                    _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + DAT_0069c99c) + (DAT_0069c99c << 4) - 2) * 6) >> 3;
                }
            }
            DAT_006b7414 = _f.local_d0;
            LoadStringA(app_instance, 0x1f38, (int)text_buffer, 0xff);
            _f.local_d4 = (int)text_buffer;
            sprintf((int)_f.local_cc, _f.local_d4, FUN_004a63f0((int)DAT_00717ad8, DAT_006b7414));
            text_colour = 0xb;
            draw_text((int)_f.local_cc, 0xaf, 0x140, 0);
            LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
            _f.local_d8 = (int)text_buffer;
            strcpy((int)DAT_006dd500, _f.local_d8);
            DAT_006e5738 = 0x6e;
            FUN_00450270(0, 1);
            FUN_00450270(1, 1);
            DAT_006be6f4 = (int)DAT_00464030;
            FUN_00407470();
        }
        else {
            if (FUN_00463ea0(player_team) != 0) {
                FUN_00406e20(4);
                FUN_004e5950(0x28, player_team, DAT_0069c994);
                _f.local_4 = teams[player_team].offences * 0x61a8 + 0x186a0;
                FUN_004e5950(0x27, player_team, (unsigned int)_f.local_4 / 0x3e8);
                book_payment(player_team, 0x18, -_f.local_4);
                FUN_004e80b0(0x20, _f.local_4, (int)DAT_00475710);
            }
            else {
                LoadStringA(app_instance, 0x1f39, (int)text_buffer, 0xff);
                _f.local_dc = (int)text_buffer;
                sprintf((int)_f.local_cc, _f.local_dc, (int)(team_names + teams[DAT_0069c994].name * 0x14));
                LoadStringA(app_instance, 0x1ede, (int)title_buffer, 0xff);
                _f.local_e0 = (int)title_buffer;
                FUN_0044d760(main_window, (int)_f.local_cc, _f.local_e0, 0);
                FUN_004e5950(0x21, DAT_0069c994, 0);
                FUN_004de2e0(DAT_0069c994, 0, 8, -1);
            }
            (teams[player_team].offences)++;
        }
        return;
    }
}
