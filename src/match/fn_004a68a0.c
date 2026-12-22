// MATCH: exact
// Oracle function at virtual address 0x004a68a0.

#include "driver.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern char DAT_006514e0[];
extern char DAT_006514ec[];
extern char DAT_006515b0[];
extern char DAT_006515b2[];
extern char DAT_006515b4[];
extern char DAT_006515b6[];
extern char DAT_006515b8[];
extern char DAT_006515bc[];
extern char DAT_006515be[];
extern char DAT_006515c0[];
extern char DAT_006515c2[];
extern char DAT_006515c4[];
extern char DAT_006515d4[];
extern char DAT_00651610[];
extern char session_type;
extern int page_choice_1;
extern char DAT_0069eccc[];
extern char DAT_006b2e34[];
extern char DAT_006b2e40[];
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int show_main_page();
extern int load_team_logo();
extern int find_driver();
extern int show_message();
extern int FUN_0044d8a0();
extern int show_page();
extern int disable_control();
extern int FUN_00451620();
extern int start_session();
extern int FUN_004a3cf0();
extern int free_race_cars();
extern int FUN_004a5ce0();
extern int FUN_004a7350();
extern int FUN_004a7600();
extern int FUN_004a8310();
extern int FUN_005022a0();
extern int send_packet();
extern int wait_for_network();
extern int FUN_00530970();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int rand();

void transport_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        unsigned char local_20;
        char pad_1[3];
        short local_1c;
        char local_1a[14];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 1:
    case 4:
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
        _f.local_8 = (active_control - 1) / 3;
        if (*(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) > *(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2)) {
            (*(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2))++;
            FUN_004a5ce0(_f.local_8, 1);
        }
        return;
    case 2:
    case 5:
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
        _f.local_8 = (active_control - 2) / 3;
        if (*(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2) > 0) {
            (*(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2))--;
            FUN_004a5ce0(_f.local_8, 1);
        }
        return;
    case 3:
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
        _f.local_8 = (active_control - 3) / 3;
        _f.local_4 = *(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) * (mouse_x - 0x78) / 0x64;
        _f.local_4 = (*(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) < _f.local_4 + 1 ? *(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) : _f.local_4 + 1) > 0 ? (*(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) < _f.local_4 + 1 ? *(short *)(DAT_006515bc + page_choice_1 * 0x62 + _f.local_8 * 2) : _f.local_4 + 1) : 0;
        *(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2) = _f.local_4;
        FUN_004a5ce0(_f.local_8, 1);
        return;
    case 0x13:
        (*(char *)(DAT_00651610 + page_choice_1 * 0x62))++;
        if (*(unsigned char *)(DAT_00651610 + page_choice_1 * 0x62) >= 5) {
            *(char *)(DAT_00651610 + page_choice_1 * 0x62) = 4;
        }
        FUN_004a5ce0(6, 1);
        return;
    case 0x14:
        _f.local_20 = *(char *)(DAT_00651610 + page_choice_1 * 0x62);
        (*(char *)(DAT_00651610 + page_choice_1 * 0x62))--;
        if (_f.local_20 == 0) {
            *(char *)(DAT_00651610 + page_choice_1 * 0x62) = 0;
        }
        FUN_004a5ce0(6, 1);
        return;
    case 0x15:
        _f.local_4 = ((mouse_x - 0x78) * 5) / 0x64;
        *(char *)(DAT_00651610 + page_choice_1 * 0x62) = (_f.local_4 < 4 ? _f.local_4 : 4) > 0 ? (_f.local_4 < 4 ? _f.local_4 : 4) : 0;
        FUN_004a5ce0(6, 1);
        return;
    case 0x17:
        load_team_logo();
        FUN_004a3cf0();
        free_race_cars();
        session_type = 0;
        show_main_page();
        return;
    case 0x16:
        if (*(short *)(DAT_006515b8 + page_choice_1 * 0x62) < 2 && *(short *)(DAT_006515c4 + page_choice_1 * 0x62) >= 2) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_24 = (int)title_buffer;
            LoadStringA(app_instance, 0x2401, (int)text_buffer, 0xff);
            _f.local_28 = (int)text_buffer;
            show_message(main_window, _f.local_28, _f.local_24, 0);
            return;
        }
        if (*(short *)(DAT_006515b6 + page_choice_1 * 0x62) < 2 && *(short *)(DAT_006515c2 + page_choice_1 * 0x62) >= 2) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_2c = (int)title_buffer;
            LoadStringA(app_instance, 0x2402, (int)text_buffer, 0xff);
            _f.local_30 = (int)text_buffer;
            show_message(main_window, _f.local_30, _f.local_2c, 0);
            return;
        }
        if (((short (*)[49])DAT_006515be)[page_choice_1][0] + *(short *)(DAT_006515c0 + page_choice_1 * 0x62) + *(short *)(DAT_006515bc + page_choice_1 * 0x62) <= 0xb) {
        }
        else {
            if (((short (*)[49])DAT_006515b2)[page_choice_1][0] + *(short *)(DAT_006515b4 + page_choice_1 * 0x62) + *(short *)(DAT_006515b0 + page_choice_1 * 0x62) < 0xb) {
                LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
                _f.local_34 = (int)title_buffer;
                LoadStringA(app_instance, 0x2403, (int)text_buffer, 0xff);
                _f.local_38 = (int)text_buffer;
                show_message(main_window, _f.local_38, _f.local_34, 0);
                return;
            }
        }
        unsaved_changes = 1;
        if ((unsigned int)teams[(&page_choice_1)[0]].cash < FUN_004a7600(page_choice_1)) {
            LoadStringA(app_instance, 0x1c5a, (int)title_buffer, 0xff);
            _f.local_3c = (int)title_buffer;
            LoadStringA(app_instance, 0x1c59, (int)text_buffer, 0xff);
            _f.local_40 = (int)text_buffer;
            FUN_0044d8a0(main_window, _f.local_40, _f.local_3c, 0x30);
            *(short *)(DAT_006515d4 + page_choice_1 * 0x62) = *(short *)(DAT_006515d4 + page_choice_1 * 0x62) | 1;
        }
        FUN_004a7350();
        teams[page_choice_1].transport_cost = FUN_004a7600(page_choice_1);
        for (_f.local_8 = 0; _f.local_8 < 0x1a; _f.local_8++) {
            if (*(short *)(DAT_006b2e34 + _f.local_8 * 0x1a) == page_choice_1) {
                _f.local_c = ((unsigned short *)(DAT_0069eccc + page_choice_1 * 0xe78))[_f.local_8];
                if (*(unsigned char *)(DAT_00651610 + ((&page_choice_1)[0] + 0) * 0x62) >= *(short *)(DAT_006b2e40 + _f.local_8 * 0x1a)) {
                    _f.local_c = _f.local_c * 0x69;
                }
                else {
                    if (*(unsigned char *)(DAT_00651610 + ((&page_choice_1)[0] + 0) * 0x62) < *(short *)(DAT_006b2e40 + _f.local_8 * 0x1a)) {
                        _f.local_c = _f.local_c * 0x5a;
                    }
                    else {
                        _f.local_c = _f.local_c * 0x64;
                    }
                }
                _f.local_c = (unsigned int)_f.local_c / 0x64;
                ((short *)(DAT_0069eccc + page_choice_1 * 0xe78))[_f.local_8] = _f.local_c;
            }
        }
        for (_f.local_8 = 0; _f.local_8 < 6; _f.local_8++) {
            *(short *)(DAT_006514e0 + page_choice_1 * 0xe + _f.local_8 * 2) = *(short *)(DAT_006515b0 + page_choice_1 * 0x62 + _f.local_8 * 2);
        }
        *(short *)(DAT_006514ec + page_choice_1 * 0xe) = *(unsigned char *)(DAT_00651610 + page_choice_1 * 0x62);
        if (network_mode != 0 && network_player != 0) {
            _f.local_1c = page_choice_1;
            memcpy((int)_f.local_1a, (int)(DAT_006514e0 + page_choice_1 * 0xe), 0xe);
            send_packet(0x8b, 0, 0xfc, 0, (int)&_f.local_1c, 0x10);
            wait_for_network(0x5dc);
        }
        if (*(short *)(DAT_006515b6 + page_choice_1 * 0x62) == 3 && rand() * 7 / 0x7fff == 0) {
            _f.local_8 = find_driver(page_choice_1, 2);
            if (_f.local_8 != 0) {
                if ((char)drivers[_f.local_8].experience < 1) {
                    (drivers[_f.local_8].experience)++;
                }
                if (network_mode != 0 && network_player != 0) {
                }
                FUN_005022a0(_f.local_8, 9, 1);
                wait_for_network(0x5dc);
            }
        }
        if (network_mode != 0) {
            FUN_004a8310();
            disable_control(active_control);
            FUN_00451620(active_control, 1);
            FUN_00530970();
            return;
        }
        do {
            page_choice_1++;
            if (page_choice_1 == 0xd) {
                FUN_004a8310();
                start_session(4);
                return;
            }
        } while (teams[page_choice_1].control != 1);
        _f.local_8 = player_team;
        player_team = page_choice_1;
        load_team_logo();
        show_page(0);
        player_team = _f.local_8;
        return;
    }
}
