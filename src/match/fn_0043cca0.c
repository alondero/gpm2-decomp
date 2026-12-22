// MATCH: exact
// Oracle function at virtual address 0x0043cca0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char DAT_0069f2a4;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int DAT_006e8ed0;
extern unsigned int main_window;
extern unsigned int app_instance;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004ab610(void);
int FUN_004ab680(void);

void FUN_0043cca0(int param_1, int param_2)
{
    struct {
        char *changed_message;
        char *changed_title;
        char *first_message;
        char *first_title;
        int initial;
    } local;

    local.initial = teams[param_2].control;
    if (DAT_0069f2a4 != 0) {
        LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
        local.first_title = &title_buffer;
        LoadStringA(app_instance, 0x23b2, &text_buffer, 0xff);
        local.first_message = &text_buffer;
        FUN_0044d760(main_window, local.first_message, local.first_title, 0);
    }
    else {
        teams[param_2].control++;

        if (2 < teams[param_2].control) {
            teams[param_2].control = 0;
        }
        if (FUN_004ab610() == 0) {
            teams[param_2].control = 1;
        }
        if (teams[param_2].control == 1) {
            if (4 < FUN_004ab610()) {
                teams[param_2].control = 2;
            }
        }
        if (teams[param_2].control == 2) {
            if (FUN_004ab680() >= 4) {
                teams[param_2].control = 0;
            }
        }
        if (teams[param_2].control == local.initial) {
            LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
            local.changed_title = &title_buffer;
            LoadStringA(app_instance, 0x1162, &text_buffer, 0xff);
            local.changed_message = &text_buffer;
            FUN_0044d760(main_window, local.changed_message, local.changed_title, 0);
        }
        else {
            draw_picture(teams[param_2].control + 2, 0x23f, param_1, 0x10, 0x10, DAT_006e8ed0);
            FUN_0044d670(0x23f, param_1, 0x25d, param_1 + 0x10);
        }
    }
}
