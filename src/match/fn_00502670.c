// MATCH: exact
// Oracle function at virtual address 0x00502670.

extern char draw_illegal_car_letter_page[];
extern int DAT_0056c6c8;
extern int DAT_0056c6cc;
extern int DAT_0057b294;
extern int network_player;
extern int page_draw;
extern char stages_to_play;
extern int DAT_006b7584;
extern char text_buffer[];
extern short player_team;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int show_main_page();
extern int FUN_0041f930();
extern int show_message();
extern int show_sponsor_zones_page();
extern int FUN_004a3e30();
extern int show_race_announcement_page();
extern int FUN_00509f70();
extern int FUN_0050a6f0();
extern int FUN_00533b50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00502670(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_8 = 1;
    _f.local_4 = *(int *)(param_1 + 0x10);
    _f.local_c = param_1 + 0x20;
    for (; _f.local_10 < 4; _f.local_10++) {
        if (*(int *)(_f.local_c + 0x14) != 0) {
            switch (_f.local_4) {
            case 0:
                break;
            case 0x47:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x4d:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x32:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x75:
                if (*(int *)(_f.local_c) == 0) {
                    _f.local_8 = 0;
                }
                break;
            }
        }
        _f.local_c += 0x18;
    }
    if (*(int *)(param_1 + 0x18) < *(int *)(param_1 + 0x1c)) {
        DAT_0057b294 = 0;
    }
    if (*(int *)(param_1 + 0x18) == *(int *)(param_1 + 0x1c)) {
        DAT_0056c6c8 = 0;
        DAT_0056c6cc = 0;
        switch (_f.local_4) {
        case 0:
            switch (_f.local_8) {
                break;
            }
            return;
        case 0x47:
            FUN_00509f70();
            FUN_0041f930(_f.local_8 == 0 ? 0 : 1);
            return;
        case 0x4d:
            FUN_00509f70();
            show_sponsor_zones_page(_f.local_8);
            return;
        case 0x32:
            FUN_00509f70();
            FUN_004a3e30();
            if (_f.local_8 != 0) {
                LoadStringA(app_instance, 0x3b26, (int)text_buffer, 0xff);
                _f.local_14 = (int)text_buffer;
                show_message(main_window, _f.local_14, "Grand Prix Manager 2", 0);
                if (ui_mode == 0xb && page_draw == (int)draw_illegal_car_letter_page && DAT_006b7584 == 0xa) {
                    player_team = network_player;
                    show_main_page();
                }
            }
            else {
                stages_to_play = *(char *)(param_1 + 0x28);
                show_race_announcement_page();
            }
            return;
        case 0x75:
            if (_f.local_8 != 0) {
                FUN_00509f70();
                FUN_00533b50();
                FUN_0050a6f0();
            }
            else {
                return;
            }
            return;
        }
    }
}
