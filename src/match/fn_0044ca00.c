// MATCH: exact
// Oracle function at virtual address 0x0044ca00.

#include "network.h"

extern char app_title[];
extern int waiting_player_name_box;
extern char enough_players;
extern int link_window;
extern int network_player;
extern int network_players;
extern int link_dialog;
extern char link_team_player[];
extern char text_buffer[];
extern int app_instance;
extern int show_career_options_page();
extern int send_link_teams();
extern int list_link_teams();
extern int start_link_game();
extern int centre_window();
extern int create_chat_window();
extern int stop_link_play();
extern int close_direct_play_session();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int memset();

int __stdcall waiting_players_dialog(int handle, int param_2, int param_3, int param_4)
{
    int this_wparam;
    int local_8;
    int the_text;
    int text_2;
    int the_item_handle;

    switch (param_2) {
    case 0x110:
        centre_window(handle, link_window);
        memset((int)link_team_player, 0x64, 0xe);
        *(char *)link_team_player = 0;
        link_dialog = handle;
        waiting_player_name_box = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(waiting_player_name_box, (int)(link_players[0].name));
        LoadStringA(app_instance, 0x3e92, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        SetWindowTextA(handle, text_2);
        the_item_handle = GetDlgItem(handle, 0x3f5);
        list_link_teams(the_item_handle);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)param_3 >> 0x10 & 0xffff) {
            case 1:
                this_wparam = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                this_wparam = SendDlgItemMessageA(handle, 0x3f5, 0x150, this_wparam, 0);
                if (*(unsigned char *)(link_team_player + this_wparam) >= 0x64) {
                    *(char *)(link_team_player + this_wparam) = 0;
                    *(char *)(link_team_player + link_players[network_player].team) = 0x64;
                    link_players[network_player].team = (char)this_wparam;
                }
                send_link_teams();
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (network_players == 1) {
                LoadStringA(app_instance, 0x3e94, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                if (MessageBoxA(handle, the_text, app_title, 0x24) == 6) {
                    EndDialog(handle, 0);
                    stop_link_play();
                    show_career_options_page();
                }
                break;
            }
            if ((param_3 & 0xffff) == 0x3e9) {
                local_8 = 1;
            }
            else {
                local_8 = 2;
            }
            enough_players = 1;
            EndDialog(handle, local_8);
            create_chat_window();
            start_link_game(local_8);
            break;
        case 2:
            link_dialog = 0;
            EndDialog(handle, 0);
            close_direct_play_session();
            stop_link_play();
            show_career_options_page();
            break;
        }
        break;
    }
    return 0;
}
