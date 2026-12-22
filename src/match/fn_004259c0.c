// MATCH: exact
// Oracle function at virtual address 0x004259c0.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char DAT_005ca094;
extern char DAT_005ca188[];
extern char DAT_005ca18c[];
extern int page_choice_1;
extern char mechanic_names[];
extern char team_names[];
extern char engineer_names[];
extern char designer_names[];
extern char commercial_manager_names[];
extern int DAT_006b7424;
extern int DAT_006b7578;
extern int DAT_006b7584;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern char DAT_006e9328;
extern int app_instance;
extern char manager_names[];
extern char DAT_0071d30c[];
extern char DAT_0071e6f8[];
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void FUN_004259c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_2b4;
        int local_2b0;
        int local_2ac;
        int local_2a8;
        int local_2a4;
        int local_2a0;
        int local_29c;
        int local_298;
        int local_294;
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        int local_268;
        int local_264;
        int local_260;
        int local_25c;
        char local_258[132];
        int local_1d4;
        int local_1d0;
        int local_1cc;
        int local_1c8;
        int local_1c4;
        int local_1c0;
        char local_1bc[300];
        int local_90;
        int local_8c;
        int local_88;
        char local_84[132];
    } _f;
#pragma pack(pop)

    _f.local_1c8 = 0x5f;
    _f.local_88 = 0;
    draw_page_background(0x20);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1996, (int)text_buffer, 0xff);
    _f.local_260 = (int)text_buffer;
    sprintf((int)_f.local_1bc, _f.local_260, *(int *)(manager_names + teams[player_team].manager * 4));
    draw_text((int)_f.local_1bc, 0x91, 0x5e, 0);
    _f.local_1c8 += 0xf;
    switch (DAT_006b7584) {
    case 0xa:
        _f.local_8c = find_driver(player_team, *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c)) - 1;
        trim_name(driver_name(_f.local_8c), (int)_f.local_258);
        LoadStringA(app_instance, 0x1997, (int)text_buffer, 0xff);
        _f.local_264 = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.local_264, (int)_f.local_258);
        _f.local_1c8 += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, 0x1998, (int)text_buffer, 0xff);
        _f.local_268 = (int)text_buffer;
        draw_text(_f.local_268, 0x91, _f.local_1c8, 0);
        _f.local_25c = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
        for (_f.local_1d0 = 0; _f.local_1d0 < 0x1c && _f.local_1c8 < 0x104 && _f.local_88 < 3; _f.local_1d0++) {
            _f.local_1c0 = 0x91;
            if ((_f.local_25c & 1 << (char)_f.local_1d0) != 0) {
                if (_f.local_1d0 < 9) {
                    _f.local_1c8 += 0xf;
                    draw_text(*(int *)(DAT_0071e6f8 + _f.local_1d0 * 4), _f.local_1c0, _f.local_1c8, 0);
                }
                else {
                    _f.local_1c8 += 0xf;
                    draw_text(*(int *)(DAT_0071d30c + _f.local_1d0 * 4), _f.local_1c0, _f.local_1c8, 0);
                }
                _f.local_88++;
            }
        }
        if (_f.local_1d0 != 0x1c) {
            _f.local_1c8 += 0xf;
            LoadStringA(app_instance, 0x1999, (int)text_buffer, 0xff);
            _f.local_26c = (int)text_buffer;
            draw_text(_f.local_26c, 0x91, _f.local_1c8, 0);
        }
        else {
            if ((_f.local_25c & 1 << (char)_f.local_1d0) != 0) {
                _f.local_1c8 += 0xf;
                LoadStringA(app_instance, 0x199a, (int)text_buffer, 0xff);
                _f.local_270 = (int)text_buffer;
                draw_text(_f.local_270, 0x91, _f.local_1c8, 0);
                _f.local_1c8 += 0xf;
                LoadStringA(app_instance, 0x199b, (int)text_buffer, 0xff);
                _f.local_274 = (int)text_buffer;
                draw_text(_f.local_274, 0x91, _f.local_1c8, 0);
            }
        }
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, 0x199c, (int)text_buffer, 0xff);
        _f.local_278 = (int)text_buffer;
        draw_text(_f.local_278, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xa;
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, 0x199d, (int)text_buffer, 0xff);
        _f.local_27c = (int)text_buffer;
        draw_text(_f.local_27c, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        draw_coloured_panel_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        draw_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, _f.local_1c8, 0);
        return;
    case 0x48:
    case 0x4c:
        LoadStringA(app_instance, 0x199e, (int)text_buffer, 0xff);
        _f.local_280 = (int)text_buffer;
        strcpy((int)_f.local_1bc, _f.local_280);
        if (DAT_006e9328 == 8) {
            _f.local_90 = *(int *)(manager_names + teams[drivers[DAT_006b7578].team].manager * 4);
        }
        else {
            _f.local_90 = *(int *)(manager_names + teams[DAT_006b7578].manager * 4);
        }
        sprintf(strchr((int)_f.local_1bc, 0), " %s", _f.local_90);
        trim_name((int)_f.local_1bc, (int)_f.local_1bc);
        if (DAT_006e9328 == 8) {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            _f.local_284 = (int)text_buffer;
            sprintf(strchr((int)_f.local_1bc, 0), _f.local_284, (int)(team_names + teams[drivers[DAT_006b7578].team].name * 0x14));
        }
        else {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            _f.local_288 = (int)text_buffer;
            sprintf(strchr((int)_f.local_1bc, 0), _f.local_288, (int)(team_names + teams[DAT_006b7578].name * 0x14));
        }
        trim_name((int)_f.local_1bc, (int)_f.local_1bc);
        _f.local_1c8 += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        switch (DAT_006e9328) {
        case 4:
            _f.local_1cc = (int)(designer_names + (char)designers[DAT_006b7578].id * 0x14);
            break;
        case 5:
            _f.local_1cc = (int)(engineer_names + (char)engineers[DAT_006b7578].id * 0x14);
            break;
        case 6:
            _f.local_1cc = (int)(mechanic_names + (char)mechanics[DAT_006b7578].id * 0x14);
            break;
        case 7:
            _f.local_1cc = (int)(commercial_manager_names + (char)commercial_managers[DAT_006b7578].id * 0x14);
            break;
        case 8:
            _f.local_1cc = driver_name(DAT_006b7578);
            break;
        }
        trim_name(_f.local_1cc, (int)_f.local_84);
        LoadStringA(app_instance, 0x19a0, (int)text_buffer, 0xff);
        _f.local_28c = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.local_28c, (int)_f.local_84);
        _f.local_1c8 += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, 0x19a1, (int)text_buffer, 0xff);
        _f.local_290 = (int)text_buffer;
        draw_text(_f.local_290, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x1e;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        _f.local_294 = (int)text_buffer;
        draw_text(_f.local_294, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        draw_coloured_panel_text(_f.local_90, 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        draw_text(_f.local_90, 0x91, _f.local_1c8, 0);
        return;
    case 0x4a:
        LoadStringA(app_instance, 0x2437, (int)text_buffer, 0xff);
        _f.local_298 = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.local_298, drivers[DAT_006b7424].contract_races_left);
        _f.local_1c8 += 0x1e;
        draw_text((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x37;
        draw_coloured_panel_text(driver_name(DAT_006b7424), 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        draw_text(driver_name(DAT_006b7424), 0x91, _f.local_1c8, 0);
        return;
    case 0x49:
        LoadStringA(app_instance, 0x2436, (int)text_buffer, 0xff);
        _f.local_29c = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.local_29c, drivers[DAT_006b7424].contract_races_left, driver_name(DAT_006b7424));
        _f.local_1c8 += 0x1e;
        draw_text((int)_f.local_1bc, 0x91, _f.local_1c8, 0);
        _f.local_90 = *(int *)(manager_names + teams[drivers[DAT_006b7424].team].manager * 4);
        _f.local_1c8 += 0x2d;
        draw_coloured_panel_text(_f.local_90, 0x91, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        draw_text(_f.local_90, 0x91, _f.local_1c8, 0);
        return;
    case 0x47:
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, 0x19a3, (int)text_buffer, 0xff);
        _f.local_2a0 = (int)text_buffer;
        draw_text(_f.local_2a0, 0x91, _f.local_1c8, 0);
        switch (DAT_006e9328) {
        case 4:
            _f.local_1d4 = find_designer(player_team);
            _f.local_1cc = (int)(designer_names + (char)designers[_f.local_1d4].id * 0x14);
            _f.local_1c4 = designers[_f.local_1d4].morale;
            break;
        case 5:
            _f.local_1d4 = find_engineer(player_team);
            _f.local_1cc = (int)(engineer_names + (char)engineers[_f.local_1d4].id * 0x14);
            _f.local_1c4 = engineers[_f.local_1d4].morale;
            break;
        case 6:
            _f.local_1d4 = find_mechanic(player_team);
            _f.local_1cc = (int)(mechanic_names + (char)mechanics[_f.local_1d4].id * 0x14);
            _f.local_1c4 = mechanics[_f.local_1d4].morale;
            break;
        case 7:
            _f.local_1d4 = find_commercial_manager(player_team);
            _f.local_1cc = (int)(commercial_manager_names + (char)commercial_managers[_f.local_1d4].id * 0x14);
            _f.local_1c4 = commercial_managers[_f.local_1d4].morale;
            break;
        case 8:
            _f.local_1cc = driver_name(page_choice_1);
            _f.local_1c4 = (char)drivers[page_choice_1].morale;
            break;
        }
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, _f.local_1c4 * 2 + 0x226, (int)text_buffer, 0xff);
        _f.local_2a4 = (int)text_buffer;
        draw_text(_f.local_2a4, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        LoadStringA(app_instance, _f.local_1c4 * 2 + 0x227, (int)text_buffer, 0xff);
        _f.local_2a8 = (int)text_buffer;
        draw_text(_f.local_2a8, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0x2d;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        _f.local_2ac = (int)text_buffer;
        draw_text(_f.local_2ac, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        draw_coloured_panel_text(_f.local_1cc, 0xb9, _f.local_1c8, 0xb);
        _f.local_1c8 += 0xf;
        draw_text(_f.local_1cc, 0x91, _f.local_1c8, 0);
        _f.local_1c8 += 0xf;
        switch (DAT_006e9328) {
        case 8:
            LoadStringA(app_instance, 0x19a4, (int)text_buffer, 0xff);
            _f.local_2b0 = (int)text_buffer;
            draw_text(_f.local_2b0, 0x91, _f.local_1c8, 0);
            break;
        default:
            LoadStringA(app_instance, 4 - DAT_006e9328 + 0x12c, (int)text_buffer, 0xff);
            _f.local_2b4 = (int)text_buffer;
            draw_text(_f.local_2b4, draw_text("ex-", 0x91, _f.local_1c8, 0), _f.local_1c8, 0);
            break;
        }
        return;
    }
}
