// MATCH: exact
// Oracle function at virtual address 0x00534030.

#include "network.h"

extern char app_title[];
extern int connection_window;
extern char received_machines[];
extern char dde_queue[];
extern int game_is_hosted;
extern int dde_teams_data;
extern int dde_answer_was_empty;
extern int dde_waiting;
extern int dde_wait_is_over;
extern int join_dialog;
extern int dde_request;
extern int dde_message_window;
extern int here_we_go_data;
extern int dde_queue_place;
extern int slave_leaving_string;
extern int dde_topic;
extern int team_names_used_string;
extern char dde_queue_machine[];
extern int team_name_string;
extern int player_ready_team;
extern int teams_topic;
extern int freed_team;
extern int own_machine;
extern char known_machine_count[];
extern char computer_name[];
extern int player_ready_string;
extern int joiner_string;
extern char dde_dialog_result;
extern int packet_topic;
extern int can_send_string;
extern char new_machine[];
extern char DAT_0054ccb0[];
extern int host_dialog;
extern int test_connection_string;
extern char dde_topic_name[];
extern int here_we_go_topic;
extern int network_player;
extern int own_link_team;
extern char text_buffer[];
extern int app_instance;
extern unsigned char dde_is_ready;
extern char short_team_names[];
extern int link_machine_size;
extern int dde_connections;
extern int dde_role;
extern int dde_instance;
extern int dde_conversation;
extern int show_message_window();
extern int allocate();
extern int send_next_dde_packet();
extern int release();
extern int close_dde();
extern int find_free_machine();
extern int find_machine_by_conversation();
extern int find_machine();
extern int team_of_machine();
extern int list_free_teams();
extern int list_machines();
extern int receive_dde_packet();
extern int look_up_disconnected_machine();
extern int clear_machines();
extern int first_free_team();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
extern int __stdcall DdeCmpStringHandles(int, int);
extern int __stdcall DdeCreateDataHandle(int, int, int, int, int, int, int);
extern int __stdcall DdeGetData(int, int, int, int);
extern int __stdcall DdePostAdvise(int, int, int);
extern int __stdcall DdeQueryStringA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall lstrcmpA(int, int);
extern int memcpy();
extern int strcpy();
__declspec(dllimport) int wsprintfA();

int __stdcall dde_callback(int param_1, int param_2, int lparam, int param_4, int param_5, int data, int param_7, int param_8)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int result;
        int machine;
        char local_238[11];
        int local_22d;
        char pad_1[9];
        int machine_2;
        char title[200];
        char text_3[200];
        int i;
        int lparam;
        char local_84[128];
        int wparam;
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_1) {
    case 0x8080:
        dde_waiting = 0;
        if (data != 0) {
            dde_answer_was_empty = 0;
        }
        else {
            dde_answer_was_empty = 1;
        }
        break;
    case 0x20b0:
        if (DdeCmpStringHandles(param_5, team_names_used_string) == 0) {
            DdePostAdvise(dde_instance, dde_topic, teams_topic);
            return 0;
        }
        return 1;
    case 0x4010:
        if (param_2 != 1) {
            return 0;
        }
        _f.wparam = DdeGetData(data, 0, 0, 0);
        if (DdeCmpStringHandles(param_5, teams_topic) == 0) {
            switch (dde_request) {
            case 4:
                DdeGetData(data, (int)DAT_0054ccb0, link_machine_size << 2, 0);
                if (*(char *)DAT_0054ccb0 == 0) {
                    LoadStringA(app_instance, 0x3b52, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    strcpy((int)_f.text_3, _f.text_2);
                    LoadStringA(app_instance, 0x3b53, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    strcpy((int)_f.title, _f.text);
                    dde_message_window = show_message_window((int)_f.text_3, (int)_f.title);
                    DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
                    DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
                    close_dde(0, 0, 0, 0);
                    dde_role = 0;
                    dde_dialog_result = 0;
                    clear_machines();
                    EndDialog(join_dialog, 0);
                    return 0x8000;
                }
                list_free_teams(join_dialog);
                own_machine = find_machine((int)computer_name);
                network_player = link_machines[find_machine((int)computer_name)].player;
                own_link_team = team_of_machine(own_machine);
                player_ready_team = own_link_team;
                break;
            }
        }
        else {
            if (DdeCmpStringHandles(param_5, here_we_go_topic) == 0) {
                switch (dde_request) {
                case 4:
                    DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
                    EndDialog(join_dialog, 0);
                    break;
                }
            }
            else {
                if (allocate((int)&_f.lparam, _f.wparam) == 0) {
                    DdeGetData(data, _f.lparam, _f.wparam, 0);
                    PostMessageA(connection_window, 0x466, _f.wparam, _f.lparam);
                    release((int)&_f.lparam);
                    receive_dde_packet(data);
                }
            }
        }
        return 0x8000;
    case 0x80c2:
        switch (dde_request) {
        case 7:
            dde_wait_is_over = 1;
            break;
        default:
            look_up_disconnected_machine(lparam);
            break;
        }
        break;
    case 0x1062:
        if (game_is_hosted == 0) {
            return 0;
        }
        *(int *)new_machine = find_free_machine();
        link_machines[*(int *)new_machine].player = *(char *)new_machine;
        if (*(int *)new_machine == 4) {
            return 0;
        }
        DdeQueryStringA(dde_instance, param_5, (int)_f.local_84, 0x80, 0);
        if (lstrcmpA((int)_f.local_84, app_title) != 0) {
            return 0;
        }
        DdeQueryStringA(dde_instance, param_4, (int)_f.local_84, 0x80, 0);
        if (lstrcmpA((int)_f.local_84, (int)dde_topic_name) != 0) {
            return 0;
        }
        return 1;
    case 0x8072:
        dde_conversation = lparam;
        return 0;
    case 0x4090:
        if (param_2 != 1) {
            return 0;
        }
        if (DdeCmpStringHandles(param_5, can_send_string) == 0) {
            DdeGetData(data, (int)&_f.machine_2, 2, 0);
            send_next_dde_packet(_f.machine_2);
            return 0x8000;
        }
        _f.wparam = DdeGetData(data, 0, 0, 0);
        if (allocate((int)&_f.lparam, _f.wparam) == 0) {
            DdeGetData(data, _f.lparam, _f.wparam, 0);
            if (DdeCmpStringHandles(param_5, joiner_string) == 0) {
                *(int *)new_machine = find_free_machine();
                strcpy((int)(link_machines[*(int *)new_machine].name), _f.lparam);
                link_machines[*(int *)new_machine].conversation = lparam;
                freed_team = first_free_team();
                strcpy((int)(link_machines[*(int *)new_machine].team_name), (int)(short_team_names + freed_team * 0xa));
                list_machines(host_dialog);
                list_free_teams(host_dialog);
                dde_connections++;
                PostMessageA(connection_window, 0x464, 0, lparam);
            }
            else {
                if (DdeCmpStringHandles(param_5, team_name_string) == 0) {
                    own_machine = find_machine_by_conversation(lparam);
                    wsprintfA((int)(link_machines[own_machine].team_name), _f.lparam);
                    list_machines(host_dialog);
                    list_free_teams(host_dialog);
                    DdePostAdvise(dde_instance, dde_topic, teams_topic);
                }
                else {
                    if (DdeCmpStringHandles(param_5, player_ready_string) == 0) {
                        own_machine = find_machine(_f.lparam);
                        link_machines[own_machine].difficulty = *(int *)(_f.lparam + 0x36);
                        link_machines[own_machine].team = *(int *)(_f.lparam + 0x32);
                    }
                    else {
                        if (DdeCmpStringHandles(param_5, test_connection_string) == 0) {
                            if (dde_request == 2) {
                                return 0;
                            }
                        }
                        else {
                            if (DdeCmpStringHandles(param_5, slave_leaving_string) == 0) {
                                own_machine = find_machine(_f.lparam);
                                memcpy((int)received_machines, (int)DAT_0054ccb0, 0x118);
                                *(int *)known_machine_count = 0;
                                for (_f.i = 0; _f.i < 4; _f.i++) {
                                    link_machines[_f.i].conversation = 0;
                                    link_machines[_f.i].name[0] = 0;
                                    if (_f.i == own_machine) {
                                        continue;
                                    }
                                    strcpy((int)(link_machines[*(int *)known_machine_count].name), (int)(received_machines + _f.i * 0x46));
                                    link_machines[*(int *)known_machine_count].conversation = *(int *)((received_machines + 20) + _f.i * 0x46);
                                    strcpy((int)(link_machines[*(int *)known_machine_count].team_name), (int)(received_machines + _f.i * 0x46 + 0x18));
                                    link_machines[*(int *)known_machine_count].player = *(char *)known_machine_count;
                                    (*(int *)known_machine_count)++;
                                }
                                dde_connections--;
                                list_machines(host_dialog);
                                list_free_teams(host_dialog);
                                DdePostAdvise(dde_instance, dde_topic, teams_topic);
                            }
                            else {
                                PostMessageA(connection_window, 0x466, _f.wparam, _f.lparam);
                                DdeGetData(data, (int)_f.local_238, 0x16, 0);
                                _f.machine = _f.local_22d;
                                send_next_dde_packet(_f.machine);
                                receive_dde_packet(data);
                            }
                        }
                    }
                }
            }
            release((int)&_f.lparam);
            return 0x8000;
        }
        break;
    case 0x1030:
        return 1;
    case 0x2022:
        if (DdeCmpStringHandles(param_5, packet_topic) == 0) {
            if (lparam == 0) {
                break;
            }
            if (link_machines[*(int *)(dde_queue_machine + dde_queue_place * 4)].conversation == lparam) {
                _f.i = dde_queue_place;
                if (dde_is_ready != 0 && *(int *)(dde_queue + _f.i * 4) != 0) {
                    _f.result = *(int *)(dde_queue + _f.i * 4);
                    dde_is_ready = 0;
                    return _f.result;
                }
            }
        }
        else {
            if (DdeCmpStringHandles(param_5, teams_topic) == 0) {
                dde_teams_data = DdeCreateDataHandle(dde_instance, (int)DAT_0054ccb0, 0x118, 0, teams_topic, 1, 0);
                return dde_teams_data;
            }
            else {
                if (DdeCmpStringHandles(param_5, here_we_go_topic) == 0) {
                    dde_teams_data = DdeCreateDataHandle(dde_instance, here_we_go_data, 4, 0, here_we_go_topic, 1, 0);
                    return dde_teams_data;
                }
            }
        }
        break;
    case 0x8040:
        return 1;
    }
    return 0;
}
