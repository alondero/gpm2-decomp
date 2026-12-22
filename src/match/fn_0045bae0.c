// MATCH: exact
// Oracle function at virtual address 0x0045bae0.

#include "part.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern char newest_legal_part[];
extern char text_buffer[];
extern int control_pictures;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char part_count[];
extern char DAT_007179a0[];
extern char component_names[];
extern int load_file_block();
extern int show_message();
extern int show_message_box();
extern int fitted_part();
extern int chassis_parts_score();
extern int FUN_0045c000();
extern int book_payment();
extern int take_mechanics_work();
extern int newest_part();
extern int FUN_004ce4c0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_0045bae0(int team, int seat, int component, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int title_2;
        int format;
        int title_3;
        int format_2;
        int part;
        int local_f4;
        int component;
        int result;
        char name[232];
    } _f;
#pragma pack(pop)

    _f.result = 0;
    if (FUN_004ce4c0(component) == 0) {
        return 0;
    }
    if (*(unsigned char *)(part_count + component) - 1 == param_4) {
        _f.part = newest_part(team, component);
    }
    else {
        _f.part = param_4;
    }
    if (_f.part >= 0x10) {
        return 0;
    }
    if (*(char *)(newest_legal_part + component) < _f.part && teams[team].control == 1) {
        LoadStringA(app_instance, 0x1a50, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.name, _f.format_2, *(int *)(component_names + component * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        _f.title_3 = (int)title_buffer;
        if (show_message(main_window, (int)_f.name, _f.title_3, 0x104) == 7) {
            return 0;
        }
    }
    if (FUN_0045c000(team, param_4) == 0) {
        LoadStringA(app_instance, 0x3bb1, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.name, _f.format, *(int *)(component_names + component * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        _f.title_2 = (int)title_buffer;
        show_message_box(main_window, (int)_f.name, _f.title_2, 0);
        return 0;
    }
    _f.local_f4 = parts[(component << 4) + param_4].cost;
    if ((unsigned int)teams[team].cash >= _f.local_f4 && take_mechanics_work(team, 0xa) == 1) {
        _f.result = 1;
        book_payment(team, 0xf, _f.local_f4);
        chassis[team][seat].condition[component] = 0x64;
        if (teams[team].best_part[component] < _f.part && component != 0xa) {
            chassis[team][seat].field_56[component] = 0;
        }
        chassis[team][seat].weight = chassis_parts_score(team, seat);
        fitted_part(team, seat, component, param_4, 1);
        teams[team].best_part[component] = teams[team].best_part[component] > _f.part ? teams[team].best_part[component] : _f.part;
        if (param_5 == 1 && teams[team].control == 1) {
            if (component >= 0xb) {
                _f.component = component - 0xb;
            }
            else {
                _f.component = component;
            }
            sprintf((int)_f.name, (int)DAT_007179a0, component);
            load_file_block((int)_f.name, _f.component * 0x14a0 + control_pictures, 0x14a0, param_4);
        }
    }
    else {
        if (teams[team].control == 1) {
            _f.local_f4 = parts[(component << 4) + param_4].cost;
            if ((unsigned int)teams[team].cash < _f.local_f4) {
                LoadStringA(app_instance, 0x1a53, (int)title_buffer, 0xff);
                _f.title = (int)title_buffer;
                LoadStringA(app_instance, 0x1a52, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_message(main_window, _f.text, _f.title, 0);
            }
        }
    }
    return _f.result;
}
