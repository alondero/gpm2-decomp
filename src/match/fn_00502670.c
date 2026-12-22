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
extern int send_link_lobby_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00502670(int param_1)
{
    int local_1;
    int text_4;
    int k;
    int local_2;
    int local_c;

    k = 0;
    local_2 = 1;
    local_1 = *(int *)(param_1 + 0x10);
    local_c = param_1 + 0x20;
    for (; k < 4; k++) {
        if (*(int *)(local_c + 0x14) != 0) {
            switch (local_1) {
            case 0:
                break;
            case 0x47:
                if (*(int *)(local_c) == 1) {
                    local_2 = 0;
                }
                break;
            case 0x4d:
                if (*(int *)(local_c) == 1) {
                    local_2 = 0;
                }
                break;
            case 0x32:
                if (*(int *)(local_c) == 1) {
                    local_2 = 0;
                }
                break;
            case 0x75:
                if (*(int *)(local_c) == 0) {
                    local_2 = 0;
                }
                break;
            }
        }
        local_c += 0x18;
    }
    if (*(int *)(param_1 + 0x18) < *(int *)(param_1 + 0x1c)) {
        DAT_0057b294 = 0;
    }
    if (*(int *)(param_1 + 0x18) == *(int *)(param_1 + 0x1c)) {
        DAT_0056c6c8 = 0;
        DAT_0056c6cc = 0;
        switch (local_1) {
        case 0:
            switch (local_2) {
                break;
            }
            return;
        case 0x47:
            FUN_00509f70();
            FUN_0041f930(local_2 == 0 ? 0 : 1);
            return;
        case 0x4d:
            FUN_00509f70();
            show_sponsor_zones_page(local_2);
            return;
        case 0x32:
            FUN_00509f70();
            FUN_004a3e30();
            if (local_2 != 0) {
                LoadStringA(app_instance, 0x3b26, (int)text_buffer, 0xff);
                text_4 = (int)text_buffer;
                show_message(main_window, text_4, "Grand Prix Manager 2", 0);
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
            if (local_2 != 0) {
                FUN_00509f70();
                send_link_lobby_packet();
                FUN_0050a6f0();
            }
            else {
                return;
            }
            return;
        }
    }
}
