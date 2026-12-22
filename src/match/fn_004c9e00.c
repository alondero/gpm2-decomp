// MATCH: exact
// Oracle function at virtual address 0x004c9e00.

#include "staff.h"
#include "team.h"

extern int network_mode;
extern char mechanic_names[];
extern short race_index;
extern char engineer_names[];
extern char DAT_006ad16c[];
extern unsigned char season_number;
extern char designer_names[];
extern char commercial_manager_names[];
extern char DAT_006b3d4c[];
extern char text_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int count_assistants();
extern int invent_replacement();
extern int hire_assistant();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int show_message_box();
extern int trim_name();
extern int add_event();
extern int send_event();
extern int appoint_assistant();
extern int start_staff_contract();
extern int send_mail();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void reassign_staff(void)
{
    int manager_index;
    int mechanic_7;
    int other_engineer;
    int designer_6;
    int the_other_manager;
    int this_other_mechanic;
    int the_other_engineer;
    int other_designer_4;
    int this_title;
    int format_9;
    int title_4;
    int this_format;
    int title_3;
    int format_h;
    int the_title;
    int format_8;
    char local_17[56];
    int local_22;
    struct {
        int team;
        int assistant;
        char local_7bc[56];
        int count;
        char local_780[128];
    } packet_4;
    char local_16[56];
    char trimmed_6[32];
    char local_6a8[56];
    char local_670[56];
    int local_21;
    char local_15[56];
    char local_5fc[56];
    char this_text[300];
    char local_14[56];
    char local_13[20];
    char local_9[20];
    char local_8[20];
    char local_12[1060];

    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        for (packet_4.assistant = 0; packet_4.assistant < 5; packet_4.assistant++) {
            *(int *)(local_13 + packet_4.team * 0x50 + packet_4.assistant * 4) = designers[find_designer(packet_4.team)].assistants[packet_4.assistant];
            *(int *)(local_9 + packet_4.team * 0x50 + packet_4.assistant * 4) = engineers[find_engineer(packet_4.team)].assistants[packet_4.assistant];
            *(int *)(local_8 + packet_4.team * 0x50 + packet_4.assistant * 4) = mechanics[find_mechanic(packet_4.team)].assistants[packet_4.assistant];
            *(int *)(local_12 + packet_4.team * 0x50 + packet_4.assistant * 4) = commercial_managers[find_commercial_manager(packet_4.team)].assistants[packet_4.assistant];
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        *(int *)(local_670 + packet_4.team * 4) = -1;
        *(int *)(local_14 + packet_4.team * 4) = -1;
        *(int *)(local_15 + packet_4.team * 4) = -1;
        *(int *)(packet_4.local_7bc + packet_4.team * 4) = -1;
        *(int *)(local_17 + packet_4.team * 4) = -1;
        *(int *)(local_6a8 + packet_4.team * 4) = -1;
        *(int *)(local_16 + packet_4.team * 4) = -1;
        *(int *)(local_5fc + packet_4.team * 4) = -1;
        if (teams[packet_4.team].control != 2) {
            local_22 = find_designer(packet_4.team);
            designers[local_22].contract_left--;
            if (designers[local_22].contract_left == 0) {
                *(int *)(local_670 + packet_4.team * 4) = local_22;
                if (teams[packet_4.team].contracts[0].person <= 0x20) {
                    *(int *)(local_17 + packet_4.team * 4) = teams[packet_4.team].contracts[0].person;
                }
                designers[local_22].team = 0xd;
            }
            else {
                *(int *)(local_17 + packet_4.team * 4) = local_22;
            }
            local_22 = find_engineer(packet_4.team);
            engineers[local_22].contract_left--;
            if (engineers[local_22].contract_left == 0) {
                *(int *)(local_14 + packet_4.team * 4) = local_22;
                if (teams[packet_4.team].contracts[1].person <= 0x20) {
                    *(int *)(local_6a8 + packet_4.team * 4) = teams[packet_4.team].contracts[1].person;
                }
                engineers[local_22].team = 0xd;
            }
            else {
                *(int *)(local_6a8 + packet_4.team * 4) = local_22;
            }
            local_22 = find_mechanic(packet_4.team);
            mechanics[local_22].contract_left--;
            if (mechanics[local_22].contract_left == 0) {
                *(int *)(local_15 + packet_4.team * 4) = local_22;
                if (teams[packet_4.team].contracts[2].person <= 0x20) {
                    *(int *)(local_16 + packet_4.team * 4) = teams[packet_4.team].contracts[2].person;
                }
                mechanics[local_22].team = 0xd;
            }
            else {
                *(int *)(local_16 + packet_4.team * 4) = local_22;
            }
            local_22 = find_commercial_manager(packet_4.team);
            commercial_managers[local_22].contract_left--;
            if (commercial_managers[local_22].contract_left == 0) {
                *(int *)(packet_4.local_7bc + packet_4.team * 4) = local_22;
                if (teams[packet_4.team].contracts[3].person <= 0x20) {
                    *(int *)(local_5fc + packet_4.team * 4) = teams[packet_4.team].contracts[3].person;
                }
                commercial_managers[local_22].team = 0xd;
            }
            else {
                *(int *)(local_5fc + packet_4.team * 4) = local_22;
            }
            (teams[packet_4.team].engine_seasons)--;
            if (teams[packet_4.team].engine_seasons == 0 && teams[packet_4.team].engine_races_left == 0x10) {
                send_mail(packet_4.team, 0, 0xe, 7, teams[packet_4.team].engine_seasons, -1);
                if (season_number != 9 || race_index != 0) {
                    add_event(0x13, packet_4.team, 1, -1);
                    send_event(0x13, packet_4.team, 1, -1);
                }
            }
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        local_21 = (int)packet_4.local_780;
        packet_4.count = 0;
        if (teams[packet_4.team].control != 1) {
            continue;
        }
        if (season_number != 9 || race_index != 0) {
            if (*(int *)(local_670 + packet_4.team * 4) != -1 && *(int *)(local_17 + packet_4.team * 4) == -1) {
                trim_name((int)(designer_names + designers[*(int *)(local_670 + packet_4.team * 4)].id * 0x14), (int)trimmed_6);
                LoadStringA(app_instance, 0x23fd, (int)text_buffer, 0xff);
                format_8 = (int)text_buffer;
                sprintf((int)this_text, format_8, (int)trimmed_6);
                if (network_mode == 0 && teams[packet_4.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    the_title = (int)text_buffer;
                    show_message_box(main_window, (int)this_text, the_title, 0);
                }
                *(int *)(local_21) = 0;
                local_21 += 4;
                *(int *)(local_21) = designers[*(int *)(local_670 + packet_4.team * 4)].id;
                local_21 += 4;
                packet_4.count++;
            }
            if (*(int *)(local_14 + packet_4.team * 4) != -1 && *(int *)(local_6a8 + packet_4.team * 4) == -1) {
                trim_name((int)(engineer_names + engineers[*(int *)(local_14 + packet_4.team * 4)].id * 0x14), (int)trimmed_6);
                LoadStringA(app_instance, 0x23fe, (int)text_buffer, 0xff);
                format_h = (int)text_buffer;
                sprintf((int)this_text, format_h, (int)trimmed_6);
                if (network_mode == 0 && teams[packet_4.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    title_3 = (int)text_buffer;
                    show_message_box(main_window, (int)this_text, title_3, 0);
                }
                *(int *)(local_21) = 1;
                local_21 += 4;
                *(int *)(local_21) = engineers[*(int *)(local_14 + packet_4.team * 4)].id;
                local_21 += 4;
                packet_4.count++;
            }
            if (*(int *)(local_15 + packet_4.team * 4) != -1 && *(int *)(local_16 + packet_4.team * 4) == -1) {
                trim_name((int)(mechanic_names + mechanics[*(int *)(local_15 + packet_4.team * 4)].id * 0x14), (int)trimmed_6);
                LoadStringA(app_instance, 0x23ff, (int)text_buffer, 0xff);
                this_format = (int)text_buffer;
                sprintf((int)this_text, this_format, (int)trimmed_6);
                if (network_mode == 0 && teams[packet_4.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    title_4 = (int)text_buffer;
                    show_message_box(main_window, (int)this_text, title_4, 0);
                }
                *(int *)(local_21) = 2;
                local_21 += 4;
                *(int *)(local_21) = mechanics[*(int *)(local_15 + packet_4.team * 4)].id;
                local_21 += 4;
                packet_4.count++;
            }
            if (*(int *)(packet_4.local_7bc + packet_4.team * 4) != -1 && *(int *)(local_5fc + packet_4.team * 4) == -1) {
                trim_name((int)(commercial_manager_names + commercial_managers[*(int *)(packet_4.local_7bc + packet_4.team * 4)].id * 0x14), (int)trimmed_6);
                LoadStringA(app_instance, 0x2400, (int)text_buffer, 0xff);
                format_9 = (int)text_buffer;
                sprintf((int)this_text, format_9, (int)trimmed_6);
                if (network_mode == 0 && teams[packet_4.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    this_title = (int)text_buffer;
                    show_message_box(main_window, (int)this_text, this_title, 0);
                }
                *(int *)(local_21) = 3;
                local_21 += 4;
                *(int *)(local_21) = commercial_managers[*(int *)(packet_4.local_7bc + packet_4.team * 4)].id;
                local_21 += 4;
                packet_4.count++;
            }
            if (network_mode != 0 && packet_4.team >= 0) {
                send_packet(0x54, 0, packet_4.team, 0, (int)&packet_4.count, 0x84);
            }
        }
    }
    for (packet_4.assistant = 0; packet_4.assistant < 0xd; packet_4.assistant++) {
        if (*(int *)(local_670 + packet_4.assistant * 4) != -1 && *(int *)(local_17 + packet_4.assistant * 4) >= 0 && *(int *)(local_17 + packet_4.assistant * 4) < 0x20) {
            start_staff_contract(packet_4.assistant, 4, *(int *)(local_17 + packet_4.assistant * 4));
        }
        if (*(int *)(local_14 + packet_4.assistant * 4) != -1 && *(int *)(local_6a8 + packet_4.assistant * 4) >= 0 && *(int *)(local_6a8 + packet_4.assistant * 4) < 0x20) {
            start_staff_contract(packet_4.assistant, 5, *(int *)(local_6a8 + packet_4.assistant * 4));
        }
        if (*(int *)(local_15 + packet_4.assistant * 4) != -1 && *(int *)(local_16 + packet_4.assistant * 4) >= 0 && *(int *)(local_16 + packet_4.assistant * 4) < 0x20) {
            start_staff_contract(packet_4.assistant, 6, *(int *)(local_16 + packet_4.assistant * 4));
        }
        if (*(int *)(packet_4.local_7bc + packet_4.assistant * 4) != -1 && *(int *)(local_5fc + packet_4.assistant * 4) >= 0 && *(int *)(local_5fc + packet_4.assistant * 4) < 0x20) {
            start_staff_contract(packet_4.assistant, 7, *(int *)(local_5fc + packet_4.assistant * 4));
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        if (teams[packet_4.team].control != 2) {
            if (*(int *)(local_670 + packet_4.team * 4) != -1) {
                if (*(int *)(local_17 + packet_4.team * 4) == -1) {
                    staff_kind = 4;
                    invent_replacement();
                    local_22 = hire_assistant(4, 0);
                    appoint_assistant(packet_4.team, 4, local_22);
                }
                if (*(int *)(local_17 + packet_4.team * 4) == 0x20) {
                    local_22 = hire_assistant(4, 0);
                    start_staff_contract(packet_4.team, 4, local_22);
                }
            }
            if (*(int *)(local_14 + packet_4.team * 4) != -1) {
                if (*(int *)(local_6a8 + packet_4.team * 4) == -1) {
                    staff_kind = 5;
                    invent_replacement();
                    local_22 = hire_assistant(staff_kind, 0);
                    appoint_assistant(packet_4.team, 5, local_22);
                }
                if (*(int *)(local_6a8 + packet_4.team * 4) == 0x20) {
                    local_22 = hire_assistant(5, 0);
                    start_staff_contract(packet_4.team, 5, local_22);
                }
            }
            if (*(int *)(local_15 + packet_4.team * 4) != -1) {
                if (*(int *)(local_16 + packet_4.team * 4) == -1) {
                    staff_kind = 6;
                    invent_replacement();
                    local_22 = hire_assistant(6, 0);
                    appoint_assistant(packet_4.team, 6, local_22);
                }
                if (*(int *)(local_16 + packet_4.team * 4) == 0x20) {
                    local_22 = hire_assistant(6, 0);
                    start_staff_contract(packet_4.team, 6, local_22);
                }
            }
            if (*(int *)(packet_4.local_7bc + packet_4.team * 4) != -1) {
                if (*(int *)(local_5fc + packet_4.team * 4) == -1) {
                    staff_kind = 7;
                    invent_replacement();
                    local_22 = hire_assistant(7, 0);
                    appoint_assistant(packet_4.team, 7, local_22);
                }
                if (*(int *)(local_5fc + packet_4.team * 4) == 0x20) {
                    local_22 = hire_assistant(7, 0);
                    start_staff_contract(packet_4.team, 7, local_22);
                }
            }
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        for (packet_4.assistant = 0; packet_4.assistant < 5; packet_4.assistant++) {
            other_designer_4 = find_designer(packet_4.team);
            designers[other_designer_4].assistants[packet_4.assistant] = ((int (*)[20])local_13)[packet_4.team][packet_4.assistant];
            the_other_engineer = find_engineer(packet_4.team);
            engineers[the_other_engineer].assistants[packet_4.assistant] = *(int *)(local_9 + packet_4.team * 0x50 + packet_4.assistant * 4);
            this_other_mechanic = find_mechanic(packet_4.team);
            ((short (*)[38])(DAT_006ad16c + packet_4.assistant * 2))[this_other_mechanic][0] = ((int (*)[20])local_8)[packet_4.team][packet_4.assistant];
            the_other_manager = find_commercial_manager(packet_4.team);
            commercial_managers[the_other_manager].assistants[packet_4.assistant] = *(int *)(local_12 + packet_4.team * 0x50 + packet_4.assistant * 4);
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        if (teams[packet_4.team].control != 2) {
            local_22 = find_designer(packet_4.team);
            if (designers[local_22].contract_left == 1) {
                teams[packet_4.team].contracts[0].person = 0x21;
            }
            local_22 = find_engineer(packet_4.team);
            if (engineers[local_22].contract_left == 1) {
                teams[packet_4.team].contracts[1].person = 0x21;
            }
            local_22 = find_mechanic(packet_4.team);
            if (mechanics[local_22].contract_left == 1) {
                teams[packet_4.team].contracts[2].person = 0x21;
            }
            local_22 = find_commercial_manager(packet_4.team);
            if (commercial_managers[local_22].contract_left == 1) {
                teams[packet_4.team].contracts[3].person = 0x21;
            }
        }
    }
    for (packet_4.team = 0; packet_4.team < 0xd; packet_4.team++) {
        if (teams[packet_4.team].control != 2) {
            if ((*(int *)(local_17 + packet_4.team * 4) == -1 || *(int *)(local_17 + packet_4.team * 4) == 0x20) && count_assistants(packet_4.team, 4) > 1) {
                for (packet_4.assistant = 4; packet_4.assistant >= 0; packet_4.assistant--) {
                    if (designers[find_designer(packet_4.team)].assistants[packet_4.assistant] != 0) {
                        designer_6 = find_designer(packet_4.team);
                        (*(short *)((int)((unsigned int)(int)DAT_006b3d4c + (packet_4.assistant * 2)) + designer_6 * 0x4c))--;
                        break;
                    }
                }
            }
            if ((*(int *)(local_6a8 + packet_4.team * 4) == -1 || *(int *)(local_6a8 + packet_4.team * 4) == 0x20) && count_assistants(packet_4.team, 5) > 2) {
                for (packet_4.assistant = 4; packet_4.assistant >= 0; packet_4.assistant--) {
                    if (engineers[find_engineer(packet_4.team)].assistants[packet_4.assistant] != 0) {
                        other_engineer = find_engineer(packet_4.team);
                        (engineers[other_engineer].assistants[packet_4.assistant])--;
                        break;
                    }
                }
            }
            if ((*(int *)(local_16 + packet_4.team * 4) == -1 || *(int *)(local_16 + packet_4.team * 4) == 0x20) && count_assistants(packet_4.team, 6) > 3) {
                for (packet_4.assistant = 4; packet_4.assistant >= 0; packet_4.assistant--) {
                    if (mechanics[find_mechanic(packet_4.team)].assistants[packet_4.assistant] != 0) {
                        mechanic_7 = find_mechanic(packet_4.team);
                        (*(short *)((int)((unsigned int)(int)DAT_006ad16c + (packet_4.assistant * 2)) + mechanic_7 * 0x4c))--;
                    }
                }
            }
            if ((*(int *)(local_5fc + packet_4.team * 4) == -1 || *(int *)(local_5fc + packet_4.team * 4) == 0x20) && count_assistants(packet_4.team, 7) > 1) {
                for (packet_4.assistant = 4; packet_4.assistant >= 0; packet_4.assistant--) {
                    if (commercial_managers[find_commercial_manager(packet_4.team)].assistants[packet_4.assistant] != 0) {
                        manager_index = find_commercial_manager(packet_4.team);
                        (commercial_managers[manager_index].assistants[packet_4.assistant])--;
                        break;
                    }
                }
            }
        }
    }
    for (packet_4.assistant = 0; packet_4.assistant < 0x20; packet_4.assistant++) {
        packet_4.team = (char)commercial_managers[packet_4.assistant].team;
        if (packet_4.team < 0xe && teams[packet_4.team].control != 1 && commercial_managers[packet_4.assistant].commission > 5) {
            commercial_managers[packet_4.assistant].commission = 1;
        }
    }
}
