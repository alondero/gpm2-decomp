// MATCH: exact
// Oracle function at virtual address 0x004259c0.

#include "event.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned char event_index;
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
extern char staff_kind;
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

void draw_illegal_car_letter_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int format;
        int format_2;
        int text_7;
        int text_8;
        int format_3;
        int format_4;
        int format_5;
        int text_9;
        int text_10;
        int text_11;
        int text_12;
        int text_13;
        int text_14;
        int text_15;
        int format_6;
        int format_7;
        int local_25c;
        char trimmed[132];
        int person;
        int i;
        int name;
        int y;
        int morale;
        int x;
        char local_1bc[300];
        int text_16;
        int driver;
        int count;
        char trimmed_2[132];
    } _f;
#pragma pack(pop)

    _f.y = 0x5f;
    _f.count = 0;
    draw_page_background(0x20);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1996, (int)text_buffer, 0xff);
    _f.format_7 = (int)text_buffer;
    sprintf((int)_f.local_1bc, _f.format_7, *(int *)(manager_names + teams[player_team].manager * 4));
    draw_text((int)_f.local_1bc, 0x91, 0x5e, 0);
    _f.y += 0xf;
    switch (DAT_006b7584) {
    case 0xa:
        _f.driver = find_driver(player_team, events[event_index].values[1]) - 1;
        trim_name(driver_name(_f.driver), (int)_f.trimmed);
        LoadStringA(app_instance, 0x1997, (int)text_buffer, 0xff);
        _f.format_6 = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.format_6, (int)_f.trimmed);
        _f.y += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.y, 0);
        _f.y += 0xf;
        LoadStringA(app_instance, 0x1998, (int)text_buffer, 0xff);
        _f.text_15 = (int)text_buffer;
        draw_text(_f.text_15, 0x91, _f.y, 0);
        _f.local_25c = events[event_index].values[2];
        for (_f.i = 0; _f.i < 0x1c && _f.y < 0x104 && _f.count < 3; _f.i++) {
            _f.x = 0x91;
            if ((_f.local_25c & 1 << (char)_f.i) != 0) {
                if (_f.i < 9) {
                    _f.y += 0xf;
                    draw_text(*(int *)(DAT_0071e6f8 + _f.i * 4), _f.x, _f.y, 0);
                }
                else {
                    _f.y += 0xf;
                    draw_text(*(int *)(DAT_0071d30c + _f.i * 4), _f.x, _f.y, 0);
                }
                _f.count++;
            }
        }
        if (_f.i != 0x1c) {
            _f.y += 0xf;
            LoadStringA(app_instance, 0x1999, (int)text_buffer, 0xff);
            _f.text_14 = (int)text_buffer;
            draw_text(_f.text_14, 0x91, _f.y, 0);
        }
        else {
            if ((_f.local_25c & 1 << (char)_f.i) != 0) {
                _f.y += 0xf;
                LoadStringA(app_instance, 0x199a, (int)text_buffer, 0xff);
                _f.text_13 = (int)text_buffer;
                draw_text(_f.text_13, 0x91, _f.y, 0);
                _f.y += 0xf;
                LoadStringA(app_instance, 0x199b, (int)text_buffer, 0xff);
                _f.text_12 = (int)text_buffer;
                draw_text(_f.text_12, 0x91, _f.y, 0);
            }
        }
        _f.y += 0xf;
        LoadStringA(app_instance, 0x199c, (int)text_buffer, 0xff);
        _f.text_11 = (int)text_buffer;
        draw_text(_f.text_11, 0x91, _f.y, 0);
        _f.y += 0xa;
        _f.y += 0xf;
        LoadStringA(app_instance, 0x199d, (int)text_buffer, 0xff);
        _f.text_10 = (int)text_buffer;
        draw_text(_f.text_10, 0x91, _f.y, 0);
        _f.y += 0xf;
        draw_coloured_panel_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, _f.y, 0xb);
        _f.y += 0xf;
        draw_text((int)(mechanic_names + (char)mechanics[find_mechanic(player_team)].id * 0x14), 0xb9, _f.y, 0);
        return;
    case 0x48:
    case 0x4c:
        LoadStringA(app_instance, 0x199e, (int)text_buffer, 0xff);
        _f.text_9 = (int)text_buffer;
        strcpy((int)_f.local_1bc, _f.text_9);
        if (staff_kind == 8) {
            _f.text_16 = *(int *)(manager_names + teams[drivers[DAT_006b7578].team].manager * 4);
        }
        else {
            _f.text_16 = *(int *)(manager_names + teams[DAT_006b7578].manager * 4);
        }
        sprintf(strchr((int)_f.local_1bc, 0), " %s", _f.text_16);
        trim_name((int)_f.local_1bc, (int)_f.local_1bc);
        if (staff_kind == 8) {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            _f.format_5 = (int)text_buffer;
            sprintf(strchr((int)_f.local_1bc, 0), _f.format_5, (int)(team_names + teams[drivers[DAT_006b7578].team].name * 0x14));
        }
        else {
            LoadStringA(app_instance, 0x199f, (int)text_buffer, 0xff);
            _f.format_4 = (int)text_buffer;
            sprintf(strchr((int)_f.local_1bc, 0), _f.format_4, (int)(team_names + teams[DAT_006b7578].name * 0x14));
        }
        trim_name((int)_f.local_1bc, (int)_f.local_1bc);
        _f.y += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.y, 0);
        switch (staff_kind) {
        case 4:
            _f.name = (int)(designer_names + (char)designers[DAT_006b7578].id * 0x14);
            break;
        case 5:
            _f.name = (int)(engineer_names + (char)engineers[DAT_006b7578].id * 0x14);
            break;
        case 6:
            _f.name = (int)(mechanic_names + (char)mechanics[DAT_006b7578].id * 0x14);
            break;
        case 7:
            _f.name = (int)(commercial_manager_names + (char)commercial_managers[DAT_006b7578].id * 0x14);
            break;
        case 8:
            _f.name = driver_name(DAT_006b7578);
            break;
        }
        trim_name(_f.name, (int)_f.trimmed_2);
        LoadStringA(app_instance, 0x19a0, (int)text_buffer, 0xff);
        _f.format_3 = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.format_3, (int)_f.trimmed_2);
        _f.y += 0xf;
        draw_text((int)_f.local_1bc, 0x91, _f.y, 0);
        _f.y += 0xf;
        LoadStringA(app_instance, 0x19a1, (int)text_buffer, 0xff);
        _f.text_8 = (int)text_buffer;
        draw_text(_f.text_8, 0x91, _f.y, 0);
        _f.y += 0x1e;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        draw_text(_f.text_7, 0x91, _f.y, 0);
        _f.y += 0xf;
        draw_coloured_panel_text(_f.text_16, 0x91, _f.y, 0xb);
        _f.y += 0xf;
        draw_text(_f.text_16, 0x91, _f.y, 0);
        return;
    case 0x4a:
        LoadStringA(app_instance, 0x2437, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.format_2, drivers[DAT_006b7424].contract_races_left);
        _f.y += 0x1e;
        draw_text((int)_f.local_1bc, 0x91, _f.y, 0);
        _f.y += 0x37;
        draw_coloured_panel_text(driver_name(DAT_006b7424), 0x91, _f.y, 0xb);
        _f.y += 0xf;
        draw_text(driver_name(DAT_006b7424), 0x91, _f.y, 0);
        return;
    case 0x49:
        LoadStringA(app_instance, 0x2436, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.local_1bc, _f.format, drivers[DAT_006b7424].contract_races_left, driver_name(DAT_006b7424));
        _f.y += 0x1e;
        draw_text((int)_f.local_1bc, 0x91, _f.y, 0);
        _f.text_16 = *(int *)(manager_names + teams[drivers[DAT_006b7424].team].manager * 4);
        _f.y += 0x2d;
        draw_coloured_panel_text(_f.text_16, 0x91, _f.y, 0xb);
        _f.y += 0xf;
        draw_text(_f.text_16, 0x91, _f.y, 0);
        return;
    case 0x47:
        _f.y += 0xf;
        LoadStringA(app_instance, 0x19a3, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        draw_text(_f.text_6, 0x91, _f.y, 0);
        switch (staff_kind) {
        case 4:
            _f.person = find_designer(player_team);
            _f.name = (int)(designer_names + (char)designers[_f.person].id * 0x14);
            _f.morale = designers[_f.person].morale;
            break;
        case 5:
            _f.person = find_engineer(player_team);
            _f.name = (int)(engineer_names + (char)engineers[_f.person].id * 0x14);
            _f.morale = engineers[_f.person].morale;
            break;
        case 6:
            _f.person = find_mechanic(player_team);
            _f.name = (int)(mechanic_names + (char)mechanics[_f.person].id * 0x14);
            _f.morale = mechanics[_f.person].morale;
            break;
        case 7:
            _f.person = find_commercial_manager(player_team);
            _f.name = (int)(commercial_manager_names + (char)commercial_managers[_f.person].id * 0x14);
            _f.morale = commercial_managers[_f.person].morale;
            break;
        case 8:
            _f.name = driver_name(page_choice_1);
            _f.morale = (char)drivers[page_choice_1].morale;
            break;
        }
        _f.y += 0xf;
        LoadStringA(app_instance, _f.morale * 2 + 0x226, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        draw_text(_f.text_5, 0x91, _f.y, 0);
        _f.y += 0xf;
        LoadStringA(app_instance, _f.morale * 2 + 0x227, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        draw_text(_f.text_4, 0x91, _f.y, 0);
        _f.y += 0x2d;
        LoadStringA(app_instance, 0x19a2, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        draw_text(_f.text_3, 0x91, _f.y, 0);
        _f.y += 0xf;
        draw_coloured_panel_text(_f.name, 0xb9, _f.y, 0xb);
        _f.y += 0xf;
        draw_text(_f.name, 0x91, _f.y, 0);
        _f.y += 0xf;
        switch (staff_kind) {
        case 8:
            LoadStringA(app_instance, 0x19a4, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            draw_text(_f.text_2, 0x91, _f.y, 0);
            break;
        default:
            LoadStringA(app_instance, 4 - staff_kind + 0x12c, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            draw_text(_f.text, draw_text("ex-", 0x91, _f.y, 0), _f.y, 0);
            break;
        }
        return;
    }
}
