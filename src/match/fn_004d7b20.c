// MATCH: exact
// Oracle function at virtual address 0x004d7b20.

extern char DAT_005beb90[];
extern char DAT_005beb96[];
extern char DAT_005beb9a[];
extern char DAT_005beb9e[];
extern char DAT_005beba2[];
extern short DAT_00645d02;
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_006b3d28;
extern short player_team;
extern char DAT_006e574c[];
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_area();
extern int FUN_0044fe20();
extern int FUN_0044fe90();
extern int icon_bar_action();
extern int FUN_0047a3e0();
extern int FUN_004d7290();
extern int FUN_004d8530();
extern int FUN_004d85a0();
extern int FUN_004de580();
extern int FUN_004de6b0();
extern int abs();

void FUN_004d7b20(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = player_team;
    if (active_control == 0 && DAT_00645d02 != 0xa) {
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
            if (abs(*(short *)(DAT_005beb90 + player_team * 0xb7c + page_choice_3 * 0x2a)) == 0) {
                FUN_004d8530(player_team, page_choice_3);
            }
            FUN_004de6b0(player_team);
            FUN_004d7290();
            return;
        case 1:
            *(short *)(DAT_005beb90 + player_team * 0xb7c + page_choice_3 * 0x2a) = -(*(short *)(DAT_005beb90 + player_team * 0xb7c + page_choice_3 * 0x2a));
            DAT_006b3d28 = 1;
        case 3:
            _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, 1);
            if (_f.local_8 == -1) {
                if (active_control == 1) {
                    FUN_004de6b0(player_team);
                    FUN_004d7290();
                }
            }
            else {
                page_choice_2 += 0x100;
                page_choice_3 = _f.local_8;
                FUN_004d85a0(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, 1);
                if (_f.local_8 == -1) {
                    FUN_0044fe20(3, 1);
                }
                FUN_0044fe90(4, 1);
            }
            return;
        case 4:
            _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, -1);
            if (_f.local_8 == -1) {
            }
            else {
                page_choice_2 -= 0x100;
                page_choice_3 = _f.local_8;
                FUN_004d85a0(player_team, page_choice_3);
                show_area(0x64, 0x32, 0x1c2, 0x12c);
                _f.local_8 = FUN_004de580(player_team, page_choice_1, page_choice_3, -1);
                if (_f.local_8 == -1) {
                    FUN_0044fe20(4, 1);
                }
                FUN_0044fe90(3, 1);
            }
            return;
        case 5:
            FUN_0047a3e0(*(int *)(DAT_005beb96 + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beb9a + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beb9e + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a), *(int *)(DAT_005beba2 + _f.local_4 * 0xb7c + (page_choice_3 + 0) * 0x2a));
            return;
        default:
            icon_bar_action();
            return;
        }
    }
}
