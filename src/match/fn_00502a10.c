// MATCH: exact
// Oracle function at virtual address 0x00502a10.

#include "window.h"
#include "team.h"

extern char draw_driver_offer_page[];
extern char draw_staff_offer_page[];
extern char draw_sponsor_zones_page[];
extern char draw_race_page[];
extern char draw_race_announcement_page[];
extern char draw_transport_page[];
extern int network_player;
extern int network_players;
extern char link_players[];
extern char DAT_00589fb0[];
extern int DAT_00589fb4;
extern int DAT_00589fc4;
extern char DAT_00589fcc[];
extern unsigned char session_type;
extern int DAT_00695f00;
extern int page_choice_1;
extern unsigned char stages_to_play;
extern char text_buffer[];
extern short player_team;
extern char game_folder[];
extern int main_window;
extern int app_instance;
extern char DAT_0071b80c[];
extern char DAT_0071b814[];
extern int FUN_0043c3a0();
extern int show_message();
extern int FUN_00450060();
extern int FUN_004500e0();
extern int save_or_load();
extern int FUN_005032c0();
extern int FUN_00504160();
extern int send_file();
extern int FUN_00506b90();
extern int send_packet();
extern int notice_is_open();
extern int close_notice();
extern int wait_for_network();
extern int FUN_00508290();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00502a10(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        char local_e0[16];
        int local_d0;
        char pad_1[4];
        char local_c8[200];
    } _f;
#pragma pack(pop)

    switch (*(int *)(param_1 + 0x10)) {
    case 0:
        *(int *)(param_2) = 1;
        return;
    case 0x1f:
        wait_for_network(0x3e8);
        FUN_00504160(0xfc, player_team, 0x21);
        wait_for_network(0x3e8);
        return;
    case 0x19:
        FUN_00504160(0xfc, player_team, 0x10);
        wait_for_network(0x3e8);
        return;
    case 2:
        if (teams[*(int *)(param_1)].control == 1) {
            *(int *)(param_2) = 1;
        }
        else {
            *(int *)(param_2) = 0;
        }
        teams[*(int *)(param_1)].control = 1;
        return;
    case 0x75:
        if (session_type == 0) {
            *(int *)(param_2) = 0;
        }
        else {
            if (notice_is_open() != 0 || FUN_00450060(1) != 0 || FUN_004500e0(1) != 0) {
                if (windows[0].page_draw == (int)draw_race_page && FUN_00450060(1) != 0) {
                    *(int *)(param_2) = 0;
                }
                else {
                    *(int *)(param_2) = 1;
                }
            }
            else {
                *(int *)(param_2) = 0;
            }
        }
        return;
    case 3:
        if (*(unsigned char *)(link_players + network_player * 0x22) == 1) {
            teams[*(int *)(param_1)].control = 1;
            *(int *)(DAT_00589fb0 + *(int *)(param_1 + 4) * 4) = *(int *)(param_1);
            _f.local_e8 = *(int *)(param_1);
            _f.local_ec = *(int *)(param_1 + 4);
            send_packet(0x5e, 0, 0xfb, 0, (int)&_f.local_ec, 8);
            DAT_00589fc4++;
            if ((network_players + 0) == DAT_00589fc4) {
                close_notice();
                for (_f.local_e4 = 0; ((&network_players)[0] + 0) > _f.local_e4; _f.local_e4++) {
                    FUN_005032c0(*(int *)(DAT_00589fb0 + _f.local_e4 * 4), _f.local_e4);
                    if (DAT_00589fb4 == 0) {
                        DAT_00589fb4 = *(int *)DAT_00589fb0;
                    }
                }
                FUN_0043c3a0();
                _f.local_d0 = 4;
                FUN_00506b90(0xfe, 0, (int)_f.local_e0, 0);
                sprintf((int)_f.local_c8, (int)DAT_0071b80c, (int)game_folder, "GpGame.mod");
                save_or_load(1, (int)_f.local_c8);
                send_file(0xfb, (int)DAT_0071b814, 0x46);
            }
        }
        return;
    case 4:
        close_notice();
        return;
    case 1:
        *(int *)(param_2) = 1;
        *(int *)(param_2 + 0xc) = (int)DAT_00589fcc;
        FUN_00508290();
        return;
    case 0x47:
        *(int *)(param_2) = 0;
        *(int *)(param_2 + 8) = player_team;
        if (*(int *)(param_1) == 8) {
            if (DAT_00695f00 == (int)draw_driver_offer_page && *(int *)(param_1 + 8) == page_choice_1) {
                *(int *)(param_2) = 1;
            }
        }
        else {
            if (DAT_00695f00 == (int)draw_staff_offer_page && *(int *)(param_1 + 8) == page_choice_1) {
                *(int *)(param_2) = 1;
            }
        }
        return;
    case 0x4d:
        if (DAT_00695f00 == (int)draw_sponsor_zones_page) {
            *(int *)(param_2) = 1;
        }
        else {
            *(int *)(param_2) = 0;
        }
        return;
    case 0x32:
        if ((DAT_00695f00 == (int)draw_race_announcement_page && page_choice_1 == 0) || DAT_00695f00 == (int)draw_transport_page) {
            *(int *)(param_2) = 1;
            *(int *)(param_2 + 8) = stages_to_play;
        }
        else {
            *(int *)(param_2) = 0;
            LoadStringA(app_instance, 0x3b27, (int)text_buffer, 0xff);
            _f.local_f0 = (int)text_buffer;
            show_message(main_window, _f.local_f0, "Grand Prix Manager 2", 0);
        }
        return;
    }
}
