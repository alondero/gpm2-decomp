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

char ready_to_race(int team, int session)
{
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int text_b;
    int text_2;
    int the_text;
    int unread_a;
    char this_format[100];
    int unread_m;
    int the_title;
    char format[100];
    int unread_j;
    char the_format[100];
    int unread_9;
    char text_9;
    char unused_13[196];
    char format_3[100];
    int unread_8;

    unread_9 = 0;
    unread_m = 0;
    unread_j = 0;
    unread_a = 0;
    unread_8 = 0;
    if (session == 1) {
        LoadStringA(app_instance, 0x21f1, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        strcpy((int)this_format, the_text);
        LoadStringA(app_instance, 0x21f3, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        strcpy((int)format, text_2);
        LoadStringA(app_instance, 0x21f2, (int)text_buffer, 0xff);
        text_b = (int)text_buffer;
        strcpy((int)format_3, text_b);
        LoadStringA(app_instance, 0x21f4, (int)text_buffer, 0xff);
        text_3 = (int)text_buffer;
        strcpy((int)the_format, text_3);
        LoadStringA(app_instance, 0x21f0, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
    }
    else {
        LoadStringA(app_instance, 0x21eb, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        strcpy((int)this_format, text_4);
        LoadStringA(app_instance, 0x21ed, (int)text_buffer, 0xff);
        text_5 = (int)text_buffer;
        strcpy((int)format, text_5);
        LoadStringA(app_instance, 0x21ef, (int)text_buffer, 0xff);
        text_6 = (int)text_buffer;
        strcpy((int)format_3, text_6);
        LoadStringA(app_instance, 0x21ee, (int)text_buffer, 0xff);
        text_7 = (int)text_buffer;
        strcpy((int)the_format, text_7);
        LoadStringA(app_instance, 0x21ec, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
    }
    text_9 = 0;
    if (team > -1) {
        if (teams[team].parts_supplier == 5) {
            sprintf((int)&text_9, (int)this_format, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].tyre_supplier == 5) {
            sprintf((int)&text_9, (int)format, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].fuel_supplier == 5) {
            sprintf((int)&text_9, (int)format_3, (int)(team_names + teams[team].name * 0x14));
        }
        if (teams[team].engine_seasons == 4) {
            sprintf((int)&text_9, (int)the_format, (int)(team_names + teams[team].name * 0x14));
        }
    }
    else {
        for (team = 0; team < 0xd; team++) {
            if (teams[team].control == 1) {
                if (teams[team].parts_supplier == 5) {
                    sprintf((int)&text_9, (int)this_format, (int)(team_names + teams[team].name * 0x14));
                }
                else {
                    if (teams[team].tyre_supplier == 5) {
                        sprintf((int)&text_9, (int)format, (int)(team_names + teams[team].name * 0x14));
                    }
                    else {
                        if (teams[team].fuel_supplier == 5) {
                            sprintf((int)&text_9, (int)format_3, (int)(team_names + teams[team].name * 0x14));
                        }
                        else {
                            if (teams[team].engine_seasons == 4) {
                                sprintf((int)&text_9, (int)the_format, (int)(team_names + teams[team].name * 0x14));
                            }
                        }
                    }
                }
            }
        }
    }
    if (text_9 != 0) {
        show_message(main_window, (int)&text_9, the_title, 0);
        return 0;
    }
    else {
        return 1;
    }
}
