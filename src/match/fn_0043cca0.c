// MATCH: exact
// Oracle function at virtual address 0x0043cca0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int page_button_pictures;
extern unsigned int main_window;
extern unsigned int app_instance;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int FUN_004ab610(void);
int FUN_004ab680(void);

void FUN_0043cca0(int y, int team)
{
    struct {
        char *changed_message;
        char *changed_title;
        char *first_message;
        char *first_title;
        int initial;
    } local;

    local.initial = teams[team].control;
    if (teams[0].scenario != 0) {
        LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
        local.first_title = &title_buffer;
        LoadStringA(app_instance, 0x23b2, &text_buffer, 0xff);
        local.first_message = &text_buffer;
        show_message(main_window, local.first_message, local.first_title, 0);
    }
    else {
        teams[team].control++;

        if (2 < teams[team].control) {
            teams[team].control = 0;
        }
        if (FUN_004ab610() == 0) {
            teams[team].control = 1;
        }
        if (teams[team].control == 1) {
            if (4 < FUN_004ab610()) {
                teams[team].control = 2;
            }
        }
        if (teams[team].control == 2) {
            if (FUN_004ab680() >= 4) {
                teams[team].control = 0;
            }
        }
        if (teams[team].control == local.initial) {
            LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
            local.changed_title = &title_buffer;
            LoadStringA(app_instance, 0x1162, &text_buffer, 0xff);
            local.changed_message = &text_buffer;
            show_message(main_window, local.changed_message, local.changed_title, 0);
        }
        else {
            draw_picture(teams[team].control + 2, 0x23f, y, 0x10, 0x10, page_button_pictures);
            refresh_area(0x23f, y, 0x25d, y + 0x10);
        }
    }
}
