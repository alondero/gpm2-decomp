// MATCH: exact
// Oracle function at virtual address 0x0040b590.

#include "team.h"

extern char team_names[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

char FUN_0040b590(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_290;
        int local_28c;
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        char local_26c[100];
        int local_208;
        int local_204;
        char local_200[100];
        int local_19c;
        char local_198[100];
        int local_134;
        char local_130;
        char pad_1[199];
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_134 = 0;
    _f.local_208 = 0;
    _f.local_19c = 0;
    _f.local_270 = 0;
    _f.local_4 = 0;
    if (param_2 == 1) {
        LoadStringA(app_instance, 0x21f1, (int)text_buffer, 0xff);
        _f.local_274 = (int)text_buffer;
        strcpy((int)_f.local_26c, _f.local_274);
        LoadStringA(app_instance, 0x21f3, (int)text_buffer, 0xff);
        _f.local_278 = (int)text_buffer;
        strcpy((int)_f.local_200, _f.local_278);
        LoadStringA(app_instance, 0x21f2, (int)text_buffer, 0xff);
        _f.local_27c = (int)text_buffer;
        strcpy((int)_f.local_68, _f.local_27c);
        LoadStringA(app_instance, 0x21f4, (int)text_buffer, 0xff);
        _f.local_280 = (int)text_buffer;
        strcpy((int)_f.local_198, _f.local_280);
        LoadStringA(app_instance, 0x21f0, (int)title_buffer, 0xff);
        _f.local_204 = (int)title_buffer;
    }
    else {
        LoadStringA(app_instance, 0x21eb, (int)text_buffer, 0xff);
        _f.local_284 = (int)text_buffer;
        strcpy((int)_f.local_26c, _f.local_284);
        LoadStringA(app_instance, 0x21ed, (int)text_buffer, 0xff);
        _f.local_288 = (int)text_buffer;
        strcpy((int)_f.local_200, _f.local_288);
        LoadStringA(app_instance, 0x21ef, (int)text_buffer, 0xff);
        _f.local_28c = (int)text_buffer;
        strcpy((int)_f.local_68, _f.local_28c);
        LoadStringA(app_instance, 0x21ee, (int)text_buffer, 0xff);
        _f.local_290 = (int)text_buffer;
        strcpy((int)_f.local_198, _f.local_290);
        LoadStringA(app_instance, 0x21ec, (int)title_buffer, 0xff);
        _f.local_204 = (int)title_buffer;
    }
    _f.local_130 = 0;
    if (param_1 > -1) {
        if (teams[param_1].parts_supplier == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_26c, (int)(team_names + teams[param_1].name * 0x14));
        }
        if (teams[param_1].tyre_supplier == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_200, (int)(team_names + teams[param_1].name * 0x14));
        }
        if (teams[param_1].fuel_supplier == 5) {
            sprintf((int)&_f.local_130, (int)_f.local_68, (int)(team_names + teams[param_1].name * 0x14));
        }
        if (teams[param_1].engine_seasons == 4) {
            sprintf((int)&_f.local_130, (int)_f.local_198, (int)(team_names + teams[param_1].name * 0x14));
        }
    }
    else {
        for (param_1 = 0; param_1 < 0xd; param_1++) {
            if (teams[param_1].control == 1) {
                if (teams[param_1].parts_supplier == 5) {
                    sprintf((int)&_f.local_130, (int)_f.local_26c, (int)(team_names + teams[param_1].name * 0x14));
                }
                else {
                    if (teams[param_1].tyre_supplier == 5) {
                        sprintf((int)&_f.local_130, (int)_f.local_200, (int)(team_names + teams[param_1].name * 0x14));
                    }
                    else {
                        if (teams[param_1].fuel_supplier == 5) {
                            sprintf((int)&_f.local_130, (int)_f.local_68, (int)(team_names + teams[param_1].name * 0x14));
                        }
                        else {
                            if (teams[param_1].engine_seasons == 4) {
                                sprintf((int)&_f.local_130, (int)_f.local_198, (int)(team_names + teams[param_1].name * 0x14));
                            }
                        }
                    }
                }
            }
        }
    }
    if (_f.local_130 != 0) {
        show_message(main_window, (int)&_f.local_130, _f.local_204, 0);
        return 0;
    }
    else {
        return 1;
    }
}
