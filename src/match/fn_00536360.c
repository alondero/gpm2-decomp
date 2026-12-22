// MATCH: exact
// Oracle function at virtual address 0x00536360.

#include "network.h"

extern char DAT_00542410[];
extern int DAT_00542478;
extern int connection_window;
extern int dde_waiting;
extern int DAT_005498c0;
extern int dde_request;
extern int slave_leaving_string;
extern int team_name_string;
extern char DAT_0054b960[];
extern char DAT_0054b990[];
extern int DAT_0054b9c2;
extern int DAT_0054b9c6;
extern int teams_topic;
extern char computer_name[];
extern int player_ready_string;
extern int DAT_0054cc1c;
extern unsigned char dde_dialog_result;
extern int here_we_go_topic;
extern int difficulty_choice;
extern char short_team_names[];
extern int DAT_0071c8d8;
extern int dde_conversation;
extern char DAT_0071cb90[];
extern int centre_window();
extern int show_waiting_notice();
extern int close_dde();
extern int list_free_teams();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int clear_machines();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall lstrlenA(int);
extern int sprintf();
extern int strcpy();

int __stdcall FUN_00536360(int handle, int param_2, int param_3, int param_4)
{
    char the_text[100];
    char text_2[100];
    int local_1;

    switch (param_2) {
    case 2:
        if (link_machines[0].name[0] == 0) {
            break;
        }
        DAT_0054b9c6 = difficulty_choice;
        strcpy((int)DAT_0054b990, (int)computer_name);
        DdeClientTransaction((int)DAT_0054b990, 0x3f, dde_conversation, player_ready_string, 1, 0x4090, -1, 0);
        DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
        if (dde_dialog_result != 0) {
            show_waiting_notice();
        }
        break;
    case 0x110:
        DAT_005498c0 = handle;
        dde_request = 4;
        centre_window(handle, connection_window);
        list_free_teams(handle);
        sprintf((int)DAT_00542410, (int)DAT_0071cb90, (int)DAT_0054b960);
        DAT_00542478 = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(DAT_00542478, (int)DAT_00542410);
        DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
        DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x150, DAT_0054cc1c, 0);
        return 1;
    case 0x111:
        switch (param_3) {
        case 0x3f5:
            switch ((unsigned int)param_4 >> 0x10 & 0xffff) {
            case 1:
                DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x150, DAT_0054cc1c, 0);
                FUN_00536cd0(local_1);
                DAT_0054b9c2 = DAT_0054cc1c;
                strcpy((int)text_2, (int)(short_team_names + DAT_0054cc1c * 0xa));
                DdeClientTransaction((int)text_2, lstrlenA((int)text_2) + 5, dde_conversation, team_name_string, 1, 0x4090, -1, 0);
                break;
            }
            return 1;
        case 0x3f2:
            strcpy((int)the_text, (int)computer_name);
            dde_waiting = 1;
            DdeClientTransaction((int)the_text, lstrlenA((int)the_text) + 5, dde_conversation, slave_leaving_string, 1, 0x4090, -1, 0);
            wait_for_messages(0x7d0);
            DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
            DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
            close_dde(0, 0, 0, 0);
            DAT_0071c8d8 = 0;
            dde_dialog_result = 0;
            clear_machines();
            dde_dialog_result = 0;
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
