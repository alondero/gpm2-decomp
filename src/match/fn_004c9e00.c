// MATCH: exact
// Oracle function at virtual address 0x004c9e00.

#include "text.h"
#include "staff.h"
#include "team.h"

extern int network_mode;
extern char mechanic_names[];
extern short race_index;
extern char engineer_names[];
extern unsigned char season_number;
extern char designer_names[];
extern char commercial_manager_names[];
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

struct team_assistants {
    int designers[5];
    int engineers[5];
    int mechanics[5];
    int managers[5];
};

void reassign_staff(void)
{
    int next_designers[14];
    int chief;
    struct {
        int team;
        int assistant;
        int leaving_managers[14];
        int count;
        int people_leaving[32];
    } packet;
    int the_local[14];
    char trimmed_7[32];
    int next_engineers[14];
    int old_designers_j[14];
    int next;
    int leaving_mechanics[14];
    int the_new_managers[14];
    char this_text[300];
    int the_old_engineers[14];
    struct team_assistants assistants_of[14];

    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        for (packet.assistant = 0; packet.assistant < 5; packet.assistant++) {
            assistants_of[packet.team].designers[packet.assistant] = designers[find_designer(packet.team)].assistants[packet.assistant];
            assistants_of[packet.team].engineers[packet.assistant] = engineers[find_engineer(packet.team)].assistants[packet.assistant];
            assistants_of[packet.team].mechanics[packet.assistant] = mechanics[find_mechanic(packet.team)].assistants[packet.assistant];
            assistants_of[packet.team].managers[packet.assistant] = commercial_managers[find_commercial_manager(packet.team)].assistants[packet.assistant];
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        old_designers_j[packet.team] = -1;
        the_old_engineers[packet.team] = -1;
        leaving_mechanics[packet.team] = -1;
        packet.leaving_managers[packet.team] = -1;
        next_designers[packet.team] = -1;
        next_engineers[packet.team] = -1;
        the_local[packet.team] = -1;
        the_new_managers[packet.team] = -1;
        if (teams[packet.team].control != 2) {
            chief = find_designer(packet.team);
            designers[chief].contract_left--;
            if (designers[chief].contract_left == 0) {
                old_designers_j[packet.team] = chief;
                if (teams[packet.team].contracts[0].person <= 0x20) {
                    next_designers[packet.team] = teams[packet.team].contracts[0].person;
                }
                designers[chief].team = 0xd;
            }
            else {
                next_designers[packet.team] = chief;
            }
            chief = find_engineer(packet.team);
            engineers[chief].contract_left--;
            if (engineers[chief].contract_left == 0) {
                the_old_engineers[packet.team] = chief;
                if (teams[packet.team].contracts[1].person <= 0x20) {
                    next_engineers[packet.team] = teams[packet.team].contracts[1].person;
                }
                engineers[chief].team = 0xd;
            }
            else {
                next_engineers[packet.team] = chief;
            }
            chief = find_mechanic(packet.team);
            mechanics[chief].contract_left--;
            if (mechanics[chief].contract_left == 0) {
                leaving_mechanics[packet.team] = chief;
                if (teams[packet.team].contracts[2].person <= 0x20) {
                    the_local[packet.team] = teams[packet.team].contracts[2].person;
                }
                mechanics[chief].team = 0xd;
            }
            else {
                the_local[packet.team] = chief;
            }
            chief = find_commercial_manager(packet.team);
            commercial_managers[chief].contract_left--;
            if (commercial_managers[chief].contract_left == 0) {
                packet.leaving_managers[packet.team] = chief;
                if (teams[packet.team].contracts[3].person <= 0x20) {
                    the_new_managers[packet.team] = teams[packet.team].contracts[3].person;
                }
                commercial_managers[chief].team = 0xd;
            }
            else {
                the_new_managers[packet.team] = chief;
            }
            teams[packet.team].engine_seasons--;
            if (teams[packet.team].engine_seasons == 0 && teams[packet.team].engine_races_left == 0x10) {
                send_mail(packet.team, 0, 0xe, 7, teams[packet.team].engine_seasons, -1);
                if (season_number != 9 || race_index != 0) {
                    add_event(0x13, packet.team, 1, -1);
                    send_event(0x13, packet.team, 1, -1);
                }
            }
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        next = (int)packet.people_leaving;
        packet.count = 0;
        if (teams[packet.team].control != 1) {
            continue;
        }
        if (season_number != 9 || race_index != 0) {
            if (old_designers_j[packet.team] != -1 && next_designers[packet.team] == -1) {
                trim_name((int)(designer_names + designers[old_designers_j[packet.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23fd), (int)trimmed_7);
                if (network_mode == 0 && teams[packet.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *(int *)(next) = 0;
                next += 4;
                *(int *)(next) = designers[old_designers_j[packet.team]].id;
                next += 4;
                packet.count++;
            }
            if (the_old_engineers[packet.team] != -1 && next_engineers[packet.team] == -1) {
                trim_name((int)(engineer_names + engineers[the_old_engineers[packet.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23fe), (int)trimmed_7);
                if (network_mode == 0 && teams[packet.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *(int *)(next) = 1;
                next += 4;
                *(int *)(next) = engineers[the_old_engineers[packet.team]].id;
                next += 4;
                packet.count++;
            }
            if (leaving_mechanics[packet.team] != -1 && the_local[packet.team] == -1) {
                trim_name((int)(mechanic_names + mechanics[leaving_mechanics[packet.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x23ff), (int)trimmed_7);
                if (network_mode == 0 && teams[packet.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *(int *)(next) = 2;
                next += 4;
                *(int *)(next) = mechanics[leaving_mechanics[packet.team]].id;
                next += 4;
                packet.count++;
            }
            if (packet.leaving_managers[packet.team] != -1 && the_new_managers[packet.team] == -1) {
                trim_name((int)(commercial_manager_names + commercial_managers[packet.leaving_managers[packet.team]].id * 0x14), (int)trimmed_7);
                sprintf((int)this_text, load_text(0x2400), (int)trimmed_7);
                if (network_mode == 0 && teams[packet.team].control == 1) {
                    show_message_box(main_window, (int)this_text, load_text(0x2201), 0);
                }
                *(int *)(next) = 3;
                next += 4;
                *(int *)(next) = commercial_managers[packet.leaving_managers[packet.team]].id;
                next += 4;
                packet.count++;
            }
            if (network_mode != 0 && packet.team >= 0) {
                send_packet(0x54, 0, packet.team, 0, (int)&packet.count, 0x84);
            }
        }
    }
    for (packet.assistant = 0; packet.assistant < 0xd; packet.assistant++) {
        if (old_designers_j[packet.assistant] != -1 && next_designers[packet.assistant] >= 0 && next_designers[packet.assistant] < 0x20) {
            start_staff_contract(packet.assistant, 4, next_designers[packet.assistant]);
        }
        if (the_old_engineers[packet.assistant] != -1 && next_engineers[packet.assistant] >= 0 && next_engineers[packet.assistant] < 0x20) {
            start_staff_contract(packet.assistant, 5, next_engineers[packet.assistant]);
        }
        if (leaving_mechanics[packet.assistant] != -1 && the_local[packet.assistant] >= 0 && the_local[packet.assistant] < 0x20) {
            start_staff_contract(packet.assistant, 6, the_local[packet.assistant]);
        }
        if (packet.leaving_managers[packet.assistant] != -1 && the_new_managers[packet.assistant] >= 0 && the_new_managers[packet.assistant] < 0x20) {
            start_staff_contract(packet.assistant, 7, the_new_managers[packet.assistant]);
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        if (teams[packet.team].control != 2) {
            if (old_designers_j[packet.team] != -1) {
                if (next_designers[packet.team] == -1) {
                    staff_kind = 4;
                    invent_replacement();
                    chief = hire_assistant(4, 0);
                    appoint_assistant(packet.team, 4, chief);
                }
                if (next_designers[packet.team] == 0x20) {
                    chief = hire_assistant(4, 0);
                    start_staff_contract(packet.team, 4, chief);
                }
            }
            if (the_old_engineers[packet.team] != -1) {
                if (next_engineers[packet.team] == -1) {
                    staff_kind = 5;
                    invent_replacement();
                    chief = hire_assistant(staff_kind, 0);
                    appoint_assistant(packet.team, 5, chief);
                }
                if (next_engineers[packet.team] == 0x20) {
                    chief = hire_assistant(5, 0);
                    start_staff_contract(packet.team, 5, chief);
                }
            }
            if (leaving_mechanics[packet.team] != -1) {
                if (the_local[packet.team] == -1) {
                    staff_kind = 6;
                    invent_replacement();
                    chief = hire_assistant(6, 0);
                    appoint_assistant(packet.team, 6, chief);
                }
                if (the_local[packet.team] == 0x20) {
                    chief = hire_assistant(6, 0);
                    start_staff_contract(packet.team, 6, chief);
                }
            }
            if (packet.leaving_managers[packet.team] != -1) {
                if (the_new_managers[packet.team] == -1) {
                    staff_kind = 7;
                    invent_replacement();
                    chief = hire_assistant(7, 0);
                    appoint_assistant(packet.team, 7, chief);
                }
                if (the_new_managers[packet.team] == 0x20) {
                    chief = hire_assistant(7, 0);
                    start_staff_contract(packet.team, 7, chief);
                }
            }
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        for (packet.assistant = 0; packet.assistant < 5; packet.assistant++) {
            designers[find_designer(packet.team)].assistants[packet.assistant] = assistants_of[packet.team].designers[packet.assistant];
            engineers[find_engineer(packet.team)].assistants[packet.assistant] = assistants_of[packet.team].engineers[packet.assistant];
            mechanics[find_mechanic(packet.team)].assistants[packet.assistant] = assistants_of[packet.team].mechanics[packet.assistant];
            commercial_managers[find_commercial_manager(packet.team)].assistants[packet.assistant] = assistants_of[packet.team].managers[packet.assistant];
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        if (teams[packet.team].control != 2) {
            chief = find_designer(packet.team);
            if (designers[chief].contract_left == 1) {
                teams[packet.team].contracts[0].person = 0x21;
            }
            chief = find_engineer(packet.team);
            if (engineers[chief].contract_left == 1) {
                teams[packet.team].contracts[1].person = 0x21;
            }
            chief = find_mechanic(packet.team);
            if (mechanics[chief].contract_left == 1) {
                teams[packet.team].contracts[2].person = 0x21;
            }
            chief = find_commercial_manager(packet.team);
            if (commercial_managers[chief].contract_left == 1) {
                teams[packet.team].contracts[3].person = 0x21;
            }
        }
    }
    for (packet.team = 0; packet.team < 0xd; packet.team++) {
        if (teams[packet.team].control != 2) {
            if ((next_designers[packet.team] == -1 || next_designers[packet.team] == 0x20) && count_assistants(packet.team, 4) > 1) {
                for (packet.assistant = 4; packet.assistant >= 0; packet.assistant--) {
                    if (designers[find_designer(packet.team)].assistants[packet.assistant] != 0) {
                        designers[find_designer(packet.team)].assistants[packet.assistant]--;
                        break;
                    }
                }
            }
            if ((next_engineers[packet.team] == -1 || next_engineers[packet.team] == 0x20) && count_assistants(packet.team, 5) > 2) {
                for (packet.assistant = 4; packet.assistant >= 0; packet.assistant--) {
                    if (engineers[find_engineer(packet.team)].assistants[packet.assistant] != 0) {
                        engineers[find_engineer(packet.team)].assistants[packet.assistant]--;
                        break;
                    }
                }
            }
            if ((the_local[packet.team] == -1 || the_local[packet.team] == 0x20) && count_assistants(packet.team, 6) > 3) {
                for (packet.assistant = 4; packet.assistant >= 0; packet.assistant--) {
                    if (mechanics[find_mechanic(packet.team)].assistants[packet.assistant] != 0) {
                        mechanics[find_mechanic(packet.team)].assistants[packet.assistant]--;
                    }
                }
            }
            if ((the_new_managers[packet.team] == -1 || the_new_managers[packet.team] == 0x20) && count_assistants(packet.team, 7) > 1) {
                for (packet.assistant = 4; packet.assistant >= 0; packet.assistant--) {
                    if (commercial_managers[find_commercial_manager(packet.team)].assistants[packet.assistant] != 0) {
                        commercial_managers[find_commercial_manager(packet.team)].assistants[packet.assistant]--;
                        break;
                    }
                }
            }
        }
    }
    for (packet.assistant = 0; packet.assistant < 0x20; packet.assistant++) {
        packet.team = (char)commercial_managers[packet.assistant].team;
        if (packet.team < 0xe && teams[packet.team].control != 1 && commercial_managers[packet.assistant].commission > 5) {
            commercial_managers[packet.assistant].commission = 1;
        }
    }
}
