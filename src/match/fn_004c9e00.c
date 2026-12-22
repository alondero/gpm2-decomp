// MATCH: exact
// Oracle function at virtual address 0x004c9e00.

#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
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
#pragma pack(push, 1)
    struct {
        int manager;
        int mechanic;
        int engineer;
        int designer;
        int other_manager;
        int other_mechanic;
        int other_engineer;
        int other_designer;
        int title;
        int format;
        int title_2;
        int format_2;
        int title_3;
        int format_3;
        int title_4;
        int format_4;
        char local_800[56];
        int local_7c8;
        int team;
        int assistant;
        char local_7bc[56];
        int count;
        char local_780[128];
        char local_700[56];
        char trimmed[32];
        char local_6a8[56];
        char local_670[56];
        int local_638;
        char local_634[56];
        char local_5fc[56];
        char text[300];
        char local_498[56];
        char local_460[20];
        char local_44c[20];
        char local_438[20];
        char local_424[1060];
    } _f;
#pragma pack(pop)

    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        for (_f.assistant = 0; _f.assistant < 5; _f.assistant++) {
            *(int *)(_f.local_460 + _f.team * 0x50 + _f.assistant * 4) = designers[find_designer(_f.team)].assistants[_f.assistant];
            *(int *)(_f.local_44c + _f.team * 0x50 + _f.assistant * 4) = engineers[find_engineer(_f.team)].assistants[_f.assistant];
            *(int *)(_f.local_438 + _f.team * 0x50 + _f.assistant * 4) = mechanics[find_mechanic(_f.team)].assistants[_f.assistant];
            *(int *)(_f.local_424 + _f.team * 0x50 + _f.assistant * 4) = commercial_managers[find_commercial_manager(_f.team)].assistants[_f.assistant];
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        *(int *)(_f.local_670 + _f.team * 4) = -1;
        *(int *)(_f.local_498 + _f.team * 4) = -1;
        *(int *)(_f.local_634 + _f.team * 4) = -1;
        *(int *)(_f.local_7bc + _f.team * 4) = -1;
        *(int *)(_f.local_800 + _f.team * 4) = -1;
        *(int *)(_f.local_6a8 + _f.team * 4) = -1;
        *(int *)(_f.local_700 + _f.team * 4) = -1;
        *(int *)(_f.local_5fc + _f.team * 4) = -1;
        if (teams[_f.team].control != 2) {
            _f.local_7c8 = find_designer(_f.team);
            (designers[_f.local_7c8].contract_left)--;
            if (designers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_670 + _f.team * 4) = _f.local_7c8;
                if (teams[_f.team].contracts[0].person <= 0x20) {
                    *(int *)(_f.local_800 + _f.team * 4) = teams[_f.team].contracts[0].person;
                }
                designers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_800 + _f.team * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_engineer(_f.team);
            (engineers[_f.local_7c8].contract_left)--;
            if (engineers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_498 + _f.team * 4) = _f.local_7c8;
                if (teams[_f.team].contracts[1].person <= 0x20) {
                    *(int *)(_f.local_6a8 + _f.team * 4) = teams[_f.team].contracts[1].person;
                }
                engineers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_6a8 + _f.team * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_mechanic(_f.team);
            (mechanics[_f.local_7c8].contract_left)--;
            if (mechanics[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_634 + _f.team * 4) = _f.local_7c8;
                if (teams[_f.team].contracts[2].person <= 0x20) {
                    *(int *)(_f.local_700 + _f.team * 4) = teams[_f.team].contracts[2].person;
                }
                mechanics[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_700 + _f.team * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_commercial_manager(_f.team);
            (commercial_managers[_f.local_7c8].contract_left)--;
            if (commercial_managers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_7bc + _f.team * 4) = _f.local_7c8;
                if (teams[_f.team].contracts[3].person <= 0x20) {
                    *(int *)(_f.local_5fc + _f.team * 4) = teams[_f.team].contracts[3].person;
                }
                commercial_managers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_5fc + _f.team * 4) = _f.local_7c8;
            }
            (teams[_f.team].engine_seasons)--;
            if (teams[_f.team].engine_seasons == 0 && teams[_f.team].engine_races_left == 0x10) {
                send_mail(_f.team, 0, 0xe, 7, teams[_f.team].engine_seasons, -1);
                if (season_number != 9 || race_index != 0) {
                    add_event(0x13, _f.team, 1, -1);
                    send_event(0x13, _f.team, 1, -1);
                }
            }
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        _f.local_638 = (int)_f.local_780;
        _f.count = 0;
        if (teams[_f.team].control != 1) {
            continue;
        }
        if (season_number != 9 || race_index != 0) {
            if (*(int *)(_f.local_670 + _f.team * 4) != -1 && *(int *)(_f.local_800 + _f.team * 4) == -1) {
                trim_name((int)(designer_names + (char)designers[*(int *)(_f.local_670 + _f.team * 4)].id * 0x14), (int)_f.trimmed);
                LoadStringA(app_instance, 0x23fd, (int)text_buffer, 0xff);
                _f.format_4 = (int)text_buffer;
                sprintf((int)_f.text, _f.format_4, (int)_f.trimmed);
                if (network_mode == 0 && teams[_f.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title_4 = (int)text_buffer;
                    show_message_box(main_window, (int)_f.text, _f.title_4, 0);
                }
                *(int *)(_f.local_638) = 0;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)designers[*(int *)(_f.local_670 + _f.team * 4)].id;
                _f.local_638 += 4;
                _f.count++;
            }
            if (*(int *)(_f.local_498 + _f.team * 4) != -1 && *(int *)(_f.local_6a8 + _f.team * 4) == -1) {
                trim_name((int)(engineer_names + (char)engineers[*(int *)(_f.local_498 + _f.team * 4)].id * 0x14), (int)_f.trimmed);
                LoadStringA(app_instance, 0x23fe, (int)text_buffer, 0xff);
                _f.format_3 = (int)text_buffer;
                sprintf((int)_f.text, _f.format_3, (int)_f.trimmed);
                if (network_mode == 0 && teams[_f.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title_3 = (int)text_buffer;
                    show_message_box(main_window, (int)_f.text, _f.title_3, 0);
                }
                *(int *)(_f.local_638) = 1;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)engineers[*(int *)(_f.local_498 + _f.team * 4)].id;
                _f.local_638 += 4;
                _f.count++;
            }
            if (*(int *)(_f.local_634 + _f.team * 4) != -1 && *(int *)(_f.local_700 + _f.team * 4) == -1) {
                trim_name((int)(mechanic_names + (char)mechanics[*(int *)(_f.local_634 + _f.team * 4)].id * 0x14), (int)_f.trimmed);
                LoadStringA(app_instance, 0x23ff, (int)text_buffer, 0xff);
                _f.format_2 = (int)text_buffer;
                sprintf((int)_f.text, _f.format_2, (int)_f.trimmed);
                if (network_mode == 0 && teams[_f.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title_2 = (int)text_buffer;
                    show_message_box(main_window, (int)_f.text, _f.title_2, 0);
                }
                *(int *)(_f.local_638) = 2;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)mechanics[*(int *)(_f.local_634 + _f.team * 4)].id;
                _f.local_638 += 4;
                _f.count++;
            }
            if (*(int *)(_f.local_7bc + _f.team * 4) != -1 && *(int *)(_f.local_5fc + _f.team * 4) == -1) {
                trim_name((int)(commercial_manager_names + (char)commercial_managers[*(int *)(_f.local_7bc + _f.team * 4)].id * 0x14), (int)_f.trimmed);
                LoadStringA(app_instance, 0x2400, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)_f.text, _f.format, (int)_f.trimmed);
                if (network_mode == 0 && teams[_f.team].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.title = (int)text_buffer;
                    show_message_box(main_window, (int)_f.text, _f.title, 0);
                }
                *(int *)(_f.local_638) = 3;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)commercial_managers[*(int *)(_f.local_7bc + _f.team * 4)].id;
                _f.local_638 += 4;
                _f.count++;
            }
            if (network_mode != 0 && _f.team >= 0) {
                send_packet(0x54, 0, _f.team, 0, (int)&_f.count, 0x84);
            }
        }
    }
    for (_f.assistant = 0; _f.assistant < 0xd; _f.assistant++) {
        if (*(int *)(_f.local_670 + _f.assistant * 4) != -1 && *(int *)(_f.local_800 + _f.assistant * 4) >= 0 && *(int *)(_f.local_800 + _f.assistant * 4) < 0x20) {
            start_staff_contract(_f.assistant, 4, *(int *)(_f.local_800 + _f.assistant * 4));
        }
        if (*(int *)(_f.local_498 + _f.assistant * 4) != -1 && *(int *)(_f.local_6a8 + _f.assistant * 4) >= 0 && *(int *)(_f.local_6a8 + _f.assistant * 4) < 0x20) {
            start_staff_contract(_f.assistant, 5, *(int *)(_f.local_6a8 + _f.assistant * 4));
        }
        if (*(int *)(_f.local_634 + _f.assistant * 4) != -1 && *(int *)(_f.local_700 + _f.assistant * 4) >= 0 && *(int *)(_f.local_700 + _f.assistant * 4) < 0x20) {
            start_staff_contract(_f.assistant, 6, *(int *)(_f.local_700 + _f.assistant * 4));
        }
        if (*(int *)(_f.local_7bc + _f.assistant * 4) != -1 && *(int *)(_f.local_5fc + _f.assistant * 4) >= 0 && *(int *)(_f.local_5fc + _f.assistant * 4) < 0x20) {
            start_staff_contract(_f.assistant, 7, *(int *)(_f.local_5fc + _f.assistant * 4));
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            if (*(int *)(_f.local_670 + _f.team * 4) != -1) {
                if (*(int *)(_f.local_800 + _f.team * 4) == -1) {
                    staff_kind = 4;
                    invent_replacement();
                    _f.local_7c8 = hire_assistant(4, 0);
                    appoint_assistant(_f.team, 4, _f.local_7c8);
                }
                if (*(int *)(_f.local_800 + _f.team * 4) == 0x20) {
                    _f.local_7c8 = hire_assistant(4, 0);
                    start_staff_contract(_f.team, 4, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_498 + _f.team * 4) != -1) {
                if (*(int *)(_f.local_6a8 + _f.team * 4) == -1) {
                    staff_kind = 5;
                    invent_replacement();
                    _f.local_7c8 = hire_assistant(staff_kind, 0);
                    appoint_assistant(_f.team, 5, _f.local_7c8);
                }
                if (*(int *)(_f.local_6a8 + _f.team * 4) == 0x20) {
                    _f.local_7c8 = hire_assistant(5, 0);
                    start_staff_contract(_f.team, 5, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_634 + _f.team * 4) != -1) {
                if (*(int *)(_f.local_700 + _f.team * 4) == -1) {
                    staff_kind = 6;
                    invent_replacement();
                    _f.local_7c8 = hire_assistant(6, 0);
                    appoint_assistant(_f.team, 6, _f.local_7c8);
                }
                if (*(int *)(_f.local_700 + _f.team * 4) == 0x20) {
                    _f.local_7c8 = hire_assistant(6, 0);
                    start_staff_contract(_f.team, 6, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_7bc + _f.team * 4) != -1) {
                if (*(int *)(_f.local_5fc + _f.team * 4) == -1) {
                    staff_kind = 7;
                    invent_replacement();
                    _f.local_7c8 = hire_assistant(7, 0);
                    appoint_assistant(_f.team, 7, _f.local_7c8);
                }
                if (*(int *)(_f.local_5fc + _f.team * 4) == 0x20) {
                    _f.local_7c8 = hire_assistant(7, 0);
                    start_staff_contract(_f.team, 7, _f.local_7c8);
                }
            }
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        for (_f.assistant = 0; _f.assistant < 5; _f.assistant++) {
            _f.other_designer = find_designer(_f.team);
            ((short (*)[38])(DAT_006b3d4c + _f.assistant * 2))[_f.other_designer][0] = ((int (*)[20])_f.local_460)[_f.team][((&_f.assistant)[0] + 0)];
            _f.other_engineer = find_engineer(_f.team);
            engineers[_f.other_engineer].assistants[_f.assistant] = *(int *)(_f.local_44c + _f.team * 0x50 + _f.assistant * 4);
            _f.other_mechanic = find_mechanic(_f.team);
            ((short (*)[38])(DAT_006ad16c + _f.assistant * 2))[_f.other_mechanic][0] = ((int (*)[20])_f.local_438)[_f.team][((&_f.assistant)[0] + 0)];
            _f.other_manager = find_commercial_manager(_f.team);
            commercial_managers[_f.other_manager].assistants[_f.assistant] = *(int *)(_f.local_424 + _f.team * 0x50 + _f.assistant * 4);
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            _f.local_7c8 = find_designer(_f.team);
            if (designers[_f.local_7c8].contract_left == 1) {
                teams[_f.team].contracts[0].person = 0x21;
            }
            _f.local_7c8 = find_engineer(_f.team);
            if (engineers[_f.local_7c8].contract_left == 1) {
                teams[_f.team].contracts[1].person = 0x21;
            }
            _f.local_7c8 = find_mechanic(_f.team);
            if (mechanics[_f.local_7c8].contract_left == 1) {
                teams[_f.team].contracts[2].person = 0x21;
            }
            _f.local_7c8 = find_commercial_manager(_f.team);
            if (commercial_managers[_f.local_7c8].contract_left == 1) {
                teams[_f.team].contracts[3].person = 0x21;
            }
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control != 2) {
            if ((*(int *)(_f.local_800 + _f.team * 4) == -1 || *(int *)(_f.local_800 + _f.team * 4) == 0x20) && count_assistants(_f.team, 4) > 1) {
                for (_f.assistant = 4; _f.assistant >= 0; _f.assistant--) {
                    if (designers[find_designer(_f.team)].assistants[_f.assistant] != 0) {
                        _f.designer = find_designer(_f.team);
                        (*(short *)((int)((unsigned int)(int)DAT_006b3d4c + ((_f.assistant + 0) * 2)) + _f.designer * 0x4c))--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_6a8 + _f.team * 4) == -1 || *(int *)(_f.local_6a8 + _f.team * 4) == 0x20) && count_assistants(_f.team, 5) > 2) {
                for (_f.assistant = 4; _f.assistant >= 0; _f.assistant--) {
                    if (engineers[find_engineer(_f.team)].assistants[_f.assistant] != 0) {
                        _f.engineer = find_engineer(_f.team);
                        (engineers[_f.engineer].assistants[_f.assistant])--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_700 + _f.team * 4) == -1 || *(int *)(_f.local_700 + _f.team * 4) == 0x20) && count_assistants(_f.team, 6) > 3) {
                for (_f.assistant = 4; _f.assistant >= 0; _f.assistant--) {
                    if (mechanics[find_mechanic(_f.team)].assistants[_f.assistant] != 0) {
                        _f.mechanic = find_mechanic(_f.team);
                        (*(short *)((int)((unsigned int)(int)DAT_006ad16c + ((_f.assistant + 0) * 2)) + _f.mechanic * 0x4c))--;
                    }
                }
            }
            if ((*(int *)(_f.local_5fc + _f.team * 4) == -1 || *(int *)(_f.local_5fc + _f.team * 4) == 0x20) && count_assistants(_f.team, 7) > 1) {
                for (_f.assistant = 4; _f.assistant >= 0; _f.assistant--) {
                    if (commercial_managers[find_commercial_manager(_f.team)].assistants[_f.assistant] != 0) {
                        _f.manager = find_commercial_manager(_f.team);
                        (commercial_managers[_f.manager].assistants[_f.assistant])--;
                        break;
                    }
                }
            }
        }
    }
    for (_f.assistant = 0; _f.assistant < 0x20; _f.assistant++) {
        _f.team = (char)commercial_managers[_f.assistant].team;
        if (_f.team < 0xe && teams[_f.team].control != 1 && commercial_managers[_f.assistant].commission > 5) {
            commercial_managers[_f.assistant].commission = 1;
        }
    }
}
