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
extern char DAT_006e9328;
extern int main_window;
extern int app_instance;
extern int FUN_0041de80();
extern int FUN_0041fa00();
extern int FUN_00426e40();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int FUN_0044d8a0();
extern int trim_name();
extern int FUN_004c3c40();
extern int FUN_004cbb90();
extern int FUN_004cce10();
extern int FUN_004cd1d0();
extern int send_mail();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004c9e00(void)
{
#pragma pack(push, 1)
    struct {
        int local_840;
        int local_83c;
        int local_838;
        int local_834;
        int local_830;
        int local_82c;
        int local_828;
        int local_824;
        int local_820;
        int local_81c;
        int local_818;
        int local_814;
        int local_810;
        int local_80c;
        int local_808;
        int local_804;
        char local_800[56];
        int local_7c8;
        int local_7c4;
        int local_7c0;
        char local_7bc[56];
        int local_784;
        char local_780[128];
        char local_700[56];
        char local_6c8[32];
        char local_6a8[56];
        char local_670[56];
        int local_638;
        char local_634[56];
        char local_5fc[56];
        char local_5c4[300];
        char local_498[56];
        char local_460[20];
        char local_44c[20];
        char local_438[20];
        char local_424[1060];
    } _f;
#pragma pack(pop)

    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        for (_f.local_7c0 = 0; _f.local_7c0 < 5; _f.local_7c0++) {
            *(int *)(_f.local_460 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = designers[find_designer(_f.local_7c4)].assistants[_f.local_7c0];
            *(int *)(_f.local_44c + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = engineers[find_engineer(_f.local_7c4)].assistants[_f.local_7c0];
            *(int *)(_f.local_438 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = mechanics[find_mechanic(_f.local_7c4)].assistants[_f.local_7c0];
            *(int *)(_f.local_424 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4) = commercial_managers[find_commercial_manager(_f.local_7c4)].assistants[_f.local_7c0];
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        *(int *)(_f.local_670 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_498 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_634 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_7bc + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_800 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_700 + _f.local_7c4 * 4) = -1;
        *(int *)(_f.local_5fc + _f.local_7c4 * 4) = -1;
        if (teams[_f.local_7c4].control != 2) {
            _f.local_7c8 = find_designer(_f.local_7c4);
            (designers[_f.local_7c8].contract_left)--;
            if (designers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_670 + _f.local_7c4 * 4) = _f.local_7c8;
                if (teams[_f.local_7c4].contracts[0].person <= 0x20) {
                    *(int *)(_f.local_800 + _f.local_7c4 * 4) = teams[_f.local_7c4].contracts[0].person;
                }
                designers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_800 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_engineer(_f.local_7c4);
            (engineers[_f.local_7c8].contract_left)--;
            if (engineers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_498 + _f.local_7c4 * 4) = _f.local_7c8;
                if (teams[_f.local_7c4].contracts[1].person <= 0x20) {
                    *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = teams[_f.local_7c4].contracts[1].person;
                }
                engineers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_6a8 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_mechanic(_f.local_7c4);
            (mechanics[_f.local_7c8].contract_left)--;
            if (mechanics[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_634 + _f.local_7c4 * 4) = _f.local_7c8;
                if (teams[_f.local_7c4].contracts[2].person <= 0x20) {
                    *(int *)(_f.local_700 + _f.local_7c4 * 4) = teams[_f.local_7c4].contracts[2].person;
                }
                mechanics[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_700 + _f.local_7c4 * 4) = _f.local_7c8;
            }
            _f.local_7c8 = find_commercial_manager(_f.local_7c4);
            (commercial_managers[_f.local_7c8].contract_left)--;
            if (commercial_managers[_f.local_7c8].contract_left == 0) {
                *(int *)(_f.local_7bc + _f.local_7c4 * 4) = _f.local_7c8;
                if (teams[_f.local_7c4].contracts[3].person <= 0x20) {
                    *(int *)(_f.local_5fc + _f.local_7c4 * 4) = teams[_f.local_7c4].contracts[3].person;
                }
                commercial_managers[_f.local_7c8].team = 0xd;
            }
            else {
                *(int *)(_f.local_5fc + _f.local_7c4 * 4) = _f.local_7c8;
            }
            (teams[_f.local_7c4].engine_seasons)--;
            if (teams[_f.local_7c4].engine_seasons == 0 && teams[_f.local_7c4].engine_races_left == 0x10) {
                send_mail(_f.local_7c4, 0, 0xe, 7, teams[_f.local_7c4].engine_seasons, -1);
                if (season_number != 9 || race_index != 0) {
                    FUN_004c3c40(0x13, _f.local_7c4, 1, -1);
                    FUN_004cbb90(0x13, _f.local_7c4, 1, -1);
                }
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        _f.local_638 = (int)_f.local_780;
        _f.local_784 = 0;
        if (teams[_f.local_7c4].control != 1) {
            continue;
        }
        if (season_number != 9 || race_index != 0) {
            if (*(int *)(_f.local_670 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_800 + _f.local_7c4 * 4) == -1) {
                trim_name((int)(designer_names + (char)designers[*(int *)(_f.local_670 + _f.local_7c4 * 4)].id * 0x14), (int)_f.local_6c8);
                LoadStringA(app_instance, 0x23fd, (int)text_buffer, 0xff);
                _f.local_804 = (int)text_buffer;
                sprintf((int)_f.local_5c4, _f.local_804, (int)_f.local_6c8);
                if (network_mode == 0 && teams[_f.local_7c4].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_808 = (int)text_buffer;
                    FUN_0044d8a0(main_window, (int)_f.local_5c4, _f.local_808, 0);
                }
                *(int *)(_f.local_638) = 0;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)designers[*(int *)(_f.local_670 + _f.local_7c4 * 4)].id;
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_498 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1) {
                trim_name((int)(engineer_names + (char)engineers[*(int *)(_f.local_498 + _f.local_7c4 * 4)].id * 0x14), (int)_f.local_6c8);
                LoadStringA(app_instance, 0x23fe, (int)text_buffer, 0xff);
                _f.local_80c = (int)text_buffer;
                sprintf((int)_f.local_5c4, _f.local_80c, (int)_f.local_6c8);
                if (network_mode == 0 && teams[_f.local_7c4].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_810 = (int)text_buffer;
                    FUN_0044d8a0(main_window, (int)_f.local_5c4, _f.local_810, 0);
                }
                *(int *)(_f.local_638) = 1;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)engineers[*(int *)(_f.local_498 + _f.local_7c4 * 4)].id;
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_634 + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_700 + _f.local_7c4 * 4) == -1) {
                trim_name((int)(mechanic_names + (char)mechanics[*(int *)(_f.local_634 + _f.local_7c4 * 4)].id * 0x14), (int)_f.local_6c8);
                LoadStringA(app_instance, 0x23ff, (int)text_buffer, 0xff);
                _f.local_814 = (int)text_buffer;
                sprintf((int)_f.local_5c4, _f.local_814, (int)_f.local_6c8);
                if (network_mode == 0 && teams[_f.local_7c4].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_818 = (int)text_buffer;
                    FUN_0044d8a0(main_window, (int)_f.local_5c4, _f.local_818, 0);
                }
                *(int *)(_f.local_638) = 2;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)mechanics[*(int *)(_f.local_634 + _f.local_7c4 * 4)].id;
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (*(int *)(_f.local_7bc + _f.local_7c4 * 4) != -1 && *(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1) {
                trim_name((int)(commercial_manager_names + (char)commercial_managers[*(int *)(_f.local_7bc + _f.local_7c4 * 4)].id * 0x14), (int)_f.local_6c8);
                LoadStringA(app_instance, 0x2400, (int)text_buffer, 0xff);
                _f.local_81c = (int)text_buffer;
                sprintf((int)_f.local_5c4, _f.local_81c, (int)_f.local_6c8);
                if (network_mode == 0 && teams[_f.local_7c4].control == 1) {
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_820 = (int)text_buffer;
                    FUN_0044d8a0(main_window, (int)_f.local_5c4, _f.local_820, 0);
                }
                *(int *)(_f.local_638) = 3;
                _f.local_638 += 4;
                *(int *)(_f.local_638) = (char)commercial_managers[*(int *)(_f.local_7bc + _f.local_7c4 * 4)].id;
                _f.local_638 += 4;
                _f.local_784++;
            }
            if (network_mode != 0 && _f.local_7c4 >= 0) {
                send_packet(0x54, 0, _f.local_7c4, 0, (int)&_f.local_784, 0x84);
            }
        }
    }
    for (_f.local_7c0 = 0; _f.local_7c0 < 0xd; _f.local_7c0++) {
        if (*(int *)(_f.local_670 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_800 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_800 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 4, *(int *)(_f.local_800 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_498 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_6a8 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_6a8 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 5, *(int *)(_f.local_6a8 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_634 + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_700 + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_700 + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 6, *(int *)(_f.local_700 + _f.local_7c0 * 4));
        }
        if (*(int *)(_f.local_7bc + _f.local_7c0 * 4) != -1 && *(int *)(_f.local_5fc + _f.local_7c0 * 4) >= 0 && *(int *)(_f.local_5fc + _f.local_7c0 * 4) < 0x20) {
            FUN_004cd1d0(_f.local_7c0, 7, *(int *)(_f.local_5fc + _f.local_7c0 * 4));
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (teams[_f.local_7c4].control != 2) {
            if (*(int *)(_f.local_670 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_800 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 4;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(4, 0);
                    FUN_004cce10(_f.local_7c4, 4, _f.local_7c8);
                }
                if (*(int *)(_f.local_800 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(4, 0);
                    FUN_004cd1d0(_f.local_7c4, 4, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_498 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 5;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(DAT_006e9328, 0);
                    FUN_004cce10(_f.local_7c4, 5, _f.local_7c8);
                }
                if (*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(5, 0);
                    FUN_004cd1d0(_f.local_7c4, 5, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_634 + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_700 + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 6;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(6, 0);
                    FUN_004cce10(_f.local_7c4, 6, _f.local_7c8);
                }
                if (*(int *)(_f.local_700 + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(6, 0);
                    FUN_004cd1d0(_f.local_7c4, 6, _f.local_7c8);
                }
            }
            if (*(int *)(_f.local_7bc + _f.local_7c4 * 4) != -1) {
                if (*(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1) {
                    DAT_006e9328 = 7;
                    FUN_0041fa00();
                    _f.local_7c8 = FUN_00426e40(7, 0);
                    FUN_004cce10(_f.local_7c4, 7, _f.local_7c8);
                }
                if (*(int *)(_f.local_5fc + _f.local_7c4 * 4) == 0x20) {
                    _f.local_7c8 = FUN_00426e40(7, 0);
                    FUN_004cd1d0(_f.local_7c4, 7, _f.local_7c8);
                }
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        for (_f.local_7c0 = 0; _f.local_7c0 < 5; _f.local_7c0++) {
            _f.local_824 = find_designer(_f.local_7c4);
            ((short (*)[38])(DAT_006b3d4c + _f.local_7c0 * 2))[_f.local_824][0] = ((int (*)[20])_f.local_460)[_f.local_7c4][((&_f.local_7c0)[0] + 0)];
            _f.local_828 = find_engineer(_f.local_7c4);
            engineers[_f.local_828].assistants[_f.local_7c0] = *(int *)(_f.local_44c + _f.local_7c4 * 0x50 + _f.local_7c0 * 4);
            _f.local_82c = find_mechanic(_f.local_7c4);
            ((short (*)[38])(DAT_006ad16c + _f.local_7c0 * 2))[_f.local_82c][0] = ((int (*)[20])_f.local_438)[_f.local_7c4][((&_f.local_7c0)[0] + 0)];
            _f.local_830 = find_commercial_manager(_f.local_7c4);
            commercial_managers[_f.local_830].assistants[_f.local_7c0] = *(int *)(_f.local_424 + _f.local_7c4 * 0x50 + _f.local_7c0 * 4);
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (teams[_f.local_7c4].control != 2) {
            _f.local_7c8 = find_designer(_f.local_7c4);
            if (designers[_f.local_7c8].contract_left == 1) {
                teams[_f.local_7c4].contracts[0].person = 0x21;
            }
            _f.local_7c8 = find_engineer(_f.local_7c4);
            if (engineers[_f.local_7c8].contract_left == 1) {
                teams[_f.local_7c4].contracts[1].person = 0x21;
            }
            _f.local_7c8 = find_mechanic(_f.local_7c4);
            if (mechanics[_f.local_7c8].contract_left == 1) {
                teams[_f.local_7c4].contracts[2].person = 0x21;
            }
            _f.local_7c8 = find_commercial_manager(_f.local_7c4);
            if (commercial_managers[_f.local_7c8].contract_left == 1) {
                teams[_f.local_7c4].contracts[3].person = 0x21;
            }
        }
    }
    for (_f.local_7c4 = 0; _f.local_7c4 < 0xd; _f.local_7c4++) {
        if (teams[_f.local_7c4].control != 2) {
            if ((*(int *)(_f.local_800 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_800 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 4) > 1) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (designers[find_designer(_f.local_7c4)].assistants[_f.local_7c0] != 0) {
                        _f.local_834 = find_designer(_f.local_7c4);
                        (*(short *)((int)((unsigned int)(int)DAT_006b3d4c + ((_f.local_7c0 + 0) * 2)) + _f.local_834 * 0x4c))--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_6a8 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_6a8 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 5) > 2) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (engineers[find_engineer(_f.local_7c4)].assistants[_f.local_7c0] != 0) {
                        _f.local_838 = find_engineer(_f.local_7c4);
                        (engineers[_f.local_838].assistants[_f.local_7c0])--;
                        break;
                    }
                }
            }
            if ((*(int *)(_f.local_700 + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_700 + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 6) > 3) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (mechanics[find_mechanic(_f.local_7c4)].assistants[_f.local_7c0] != 0) {
                        _f.local_83c = find_mechanic(_f.local_7c4);
                        (*(short *)((int)((unsigned int)(int)DAT_006ad16c + ((_f.local_7c0 + 0) * 2)) + _f.local_83c * 0x4c))--;
                    }
                }
            }
            if ((*(int *)(_f.local_5fc + _f.local_7c4 * 4) == -1 || *(int *)(_f.local_5fc + _f.local_7c4 * 4) == 0x20) && FUN_0041de80(_f.local_7c4, 7) > 1) {
                for (_f.local_7c0 = 4; _f.local_7c0 >= 0; _f.local_7c0--) {
                    if (commercial_managers[find_commercial_manager(_f.local_7c4)].assistants[_f.local_7c0] != 0) {
                        _f.local_840 = find_commercial_manager(_f.local_7c4);
                        (commercial_managers[_f.local_840].assistants[_f.local_7c0])--;
                        break;
                    }
                }
            }
        }
    }
    for (_f.local_7c0 = 0; _f.local_7c0 < 0x20; _f.local_7c0++) {
        _f.local_7c4 = (char)commercial_managers[_f.local_7c0].team;
        if (_f.local_7c4 < 0xe && teams[_f.local_7c4].control != 1 && commercial_managers[_f.local_7c0].commission > 5) {
            commercial_managers[_f.local_7c0].commission = 1;
        }
    }
}
