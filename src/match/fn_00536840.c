// MATCH: exact
// Oracle function at virtual address 0x00536840.

#include "network.h"

extern int DAT_0054247c;
extern int connection_window;
extern char DAT_005424f0[];
extern int DAT_005498a0;
extern int dde_waiting;
extern int dde_request;
extern int dde_topic;
extern int teams_topic;
extern char computer_name[];
extern int DAT_0054cc1c;
extern char dde_dialog_result;
extern char DAT_0054ccb0[];
extern int DAT_0054ce74;
extern int here_we_go_topic;
extern char text_buffer[];
extern int app_instance;
extern char short_team_names[];
extern int DAT_0071c8cc;
extern int dde_instance;
extern char DAT_0071cb98[];
extern int centre_window();
extern int close_dde();
extern int list_free_teams();
extern int list_machines();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int sprintf();
extern int strcpy();

int __stdcall FUN_00536840(int handle, int param_2, int param_3, int param_4)
{
    int the_text;
    int text_2;
    int local_1;

    switch (param_2) {
    case 0x110:
        centre_window(handle, connection_window);
        dde_request = 3;
        DAT_005498a0 = 1;
        DAT_0054ce74 = handle;
        list_machines(handle);
        list_free_teams(handle);
        sprintf((int)DAT_005424f0, (int)DAT_0071cb98, (int)computer_name);
        DAT_0054247c = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(DAT_0054247c, (int)DAT_005424f0);
        LoadStringA(app_instance, 0x3e92, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        SetWindowTextA(handle, text_2);
        return 1;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x3f5:
            switch ((unsigned int)param_4 >> 0x10 & 0xffff) {
            case 1:
                DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                DAT_0054cc1c = SendDlgItemMessageA(handle, 0x3f5, 0x150, DAT_0054cc1c, 0);
                FUN_00536cd0(local_1);
                strcpy((int)(link_machines[0].team_name), (int)(short_team_names + DAT_0054cc1c * 0xa));
                DdePostAdvise(dde_instance, dde_topic, teams_topic);
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (DAT_0071c8cc == 0) {
                LoadStringA(app_instance, 0x3e94, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                if (MessageBoxA(handle, the_text, "Grand Prix Manager 2", 0x24) == 6) {
                    EndDialog(handle, 0);
                    dde_dialog_result = 3;
                }
                else {
                    break;
                }
            }
            else {
                dde_waiting = 1;
                DAT_005498a0 = 0;
                DdePostAdvise(dde_instance, dde_topic, here_we_go_topic);
                wait_for_messages(0x7d0);
                EndDialog(handle, 0);
                if (param_3 == 3) {
                    dde_dialog_result = 2;
                }
                else {
                    dde_dialog_result = 1;
                }
            }
            return 1;
        case 2:
            EndDialog(handle, 0);
            dde_dialog_result = 0;
            *(char *)DAT_0054ccb0 = 0;
            dde_waiting = 1;
            DdePostAdvise(dde_instance, dde_topic, teams_topic);
            wait_for_messages(0xfa0);
            close_dde(0, 0, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}
