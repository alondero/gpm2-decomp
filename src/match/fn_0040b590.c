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

char FUN_0040b590(int team, int param_2)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int local_270;
        char format[100];
        int local_208;
        int title;
        char format_2[100];
        int local_19c;
        char format_3[100];
        int local_134;
        char text_9;
        char pad_1[199];
        char format_4[100];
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
        _f.text_8 = (int)text_buffer;
        strcpy((int)_f.format, _f.text_8);
        LoadStringA(app_instance, 0x21f3, (int)text_buffer, 0xff);
        _f.text_7 = (int)text_buffer;
        strcpy((int)_f.format_2, _f.text_7);
        LoadStringA(app_instance, 0x21f2, (int)text_buffer, 0xff);
        _f.text_6 = (int)text_buffer;
        strcpy((int)_f.format_4, _f.text_6);
        LoadStringA(app_instance, 0x21f4, (int)text_buffer, 0xff);
        _f.text_5 = (int)text_buffer;
        strcpy((int)_f.format_3, _f.text_5);
        LoadStringA(app_instance, 0x21f0, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
    }
    else {
        LoadStringA(app_instance, 0x21eb, (int)text_buffer, 0xff);
        _f.text_4 = (int)text_buffer;
        strcpy((int)_f.format, _f.text_4);
        LoadStringA(app_instance, 0x21ed, (int)text_buffer, 0xff);
        _f.text_3 = (int)text_buffer;
        strcpy((int)_f.format_2, _f.text_3);
        LoadStringA(app_instance, 0x21ef, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        strcpy((int)_f.format_4, _f.text_2);
        LoadStringA(app_instance, 0x21ee, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        strcpy((int)_f.format_3, _f.text);
        LoadStringA(app_instance, 0x21ec, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
    }
    _f.text_9 = 0;
    if (team > -1) {
        if (teams[team].parts_supplier == 5) {
            sprintf((int)&_f.text_9, (int)_f.format, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].tyre_supplier == 5) {
            sprintf((int)&_f.text_9, (int)_f.format_2, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].fuel_supplier == 5) {
            sprintf((int)&_f.text_9, (int)_f.format_4, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].engine_seasons == 4) {
            sprintf((int)&_f.text_9, (int)_f.format_3, (int)(team_names + teams[team].name * 0x14));
        }
    }
    else {
        for (team = 0; team < 0xd; team++) {
            if (teams[team].control == 1) {
                if (teams[team].parts_supplier == 5) {
                    sprintf((int)&_f.text_9, (int)_f.format, (int)(team_names + teams[team].name * 0x14));
                }
                else {
                    if (teams[team].tyre_supplier == 5) {
                        sprintf((int)&_f.text_9, (int)_f.format_2, (int)(team_names + teams[team].name * 0x14));
                    }
                    else {
                        if (teams[team].fuel_supplier == 5) {
                            sprintf((int)&_f.text_9, (int)_f.format_4, (int)(team_names + teams[team].name * 0x14));
                        }
                        else {
                            if (teams[team].engine_seasons == 4) {
                                sprintf((int)&_f.text_9, (int)_f.format_3, (int)(team_names + teams[team].name * 0x14));
                            }
                        }
                    }
                }
            }
        }
    }
    if (_f.text_9 != 0) {
        show_message(main_window, (int)&_f.text_9, _f.title, 0);
        return 0;
    }
    else {
        return 1;
    }
}
