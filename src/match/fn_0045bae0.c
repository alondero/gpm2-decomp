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
extern int FUN_0044d8a0();
extern int fitted_part();
extern int FUN_00459eb0();
extern int FUN_0045c000();
extern int book_payment();
extern int FUN_004c17b0();
extern int newest_part();
extern int FUN_004ce4c0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        char local_e8[232];
    } _f;
#pragma pack(pop)

    _f.local_ec = 0;
    if (FUN_004ce4c0(param_3) == 0) {
        return 0;
    }
    if (*(unsigned char *)(part_count + param_3) - 1 == param_4) {
        _f.local_f8 = newest_part(param_1, param_3);
    }
    else {
        _f.local_f8 = param_4;
    }
    if (_f.local_f8 >= 0x10) {
        return 0;
    }
    if (*(char *)(newest_legal_part + param_3) < _f.local_f8 && teams[param_1].control == 1) {
        LoadStringA(app_instance, 0x1a50, (int)text_buffer, 0xff);
        _f.local_fc = (int)text_buffer;
        sprintf((int)_f.local_e8, _f.local_fc, *(int *)(component_names + param_3 * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        _f.local_100 = (int)title_buffer;
        if (show_message(main_window, (int)_f.local_e8, _f.local_100, 0x104) == 7) {
            return 0;
        }
    }
    if (FUN_0045c000(param_1, param_4) == 0) {
        LoadStringA(app_instance, 0x3bb1, (int)text_buffer, 0xff);
        _f.local_104 = (int)text_buffer;
        sprintf((int)_f.local_e8, _f.local_104, *(int *)(component_names + param_3 * 4));
        LoadStringA(app_instance, 0x1a51, (int)title_buffer, 0xff);
        _f.local_108 = (int)title_buffer;
        FUN_0044d8a0(main_window, (int)_f.local_e8, _f.local_108, 0);
        return 0;
    }
    _f.local_f4 = parts[(param_3 << 4) + param_4].cost;
    if ((unsigned int)teams[param_1].cash >= _f.local_f4 && FUN_004c17b0(param_1, 0xa) == 1) {
        _f.local_ec = 1;
        book_payment(param_1, 0xf, _f.local_f4);
        chassis[param_1][param_2].condition[param_3] = 0x64;
        if (teams[param_1].best_part[param_3] < _f.local_f8 && param_3 != 0xa) {
            chassis[param_1][param_2].field_56[param_3] = 0;
        }
        chassis[param_1][param_2].weight = FUN_00459eb0(param_1, param_2);
        fitted_part(param_1, param_2, param_3, param_4, 1);
        teams[param_1].best_part[param_3] = teams[param_1].best_part[param_3] > _f.local_f8 ? teams[param_1].best_part[param_3] : _f.local_f8;
        if (param_5 == 1 && teams[param_1].control == 1) {
            if (param_3 >= 0xb) {
                _f.local_f0 = param_3 - 0xb;
            }
            else {
                _f.local_f0 = param_3;
            }
            sprintf((int)_f.local_e8, (int)DAT_007179a0, param_3);
            load_file_block((int)_f.local_e8, _f.local_f0 * 0x14a0 + control_pictures, 0x14a0, param_4);
        }
    }
    else {
        if (teams[param_1].control == 1) {
            _f.local_f4 = parts[(param_3 << 4) + param_4].cost;
            if ((unsigned int)teams[param_1].cash < _f.local_f4) {
                LoadStringA(app_instance, 0x1a53, (int)title_buffer, 0xff);
                _f.local_10c = (int)title_buffer;
                LoadStringA(app_instance, 0x1a52, (int)text_buffer, 0xff);
                _f.local_110 = (int)text_buffer;
                show_message(main_window, _f.local_110, _f.local_10c, 0);
            }
        }
    }
    return _f.local_ec;
}
