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
int count_human_teams(void);
int count_absent_teams(void);

void change_team_control(int y, int team)
{
    int initial_2;
    char *first_message_4;
    char *changed_message_3;
    char *this_first_title;
    char *the_changed_title;

    initial_2 = teams[team].control;
    if (teams[0].scenario != 0) {
        LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
        this_first_title = &title_buffer;
        LoadStringA(app_instance, 0x23b2, &text_buffer, 0xff);
        first_message_4 = &text_buffer;
        show_message(main_window, first_message_4, this_first_title, 0);
    }
    else {
        teams[team].control++;

        if (2 < teams[team].control) {
            teams[team].control = 0;
        }
        if (count_human_teams() == 0) {
            teams[team].control = 1;
        }
        if (teams[team].control == 1) {
            if (4 < count_human_teams()) {
                teams[team].control = 2;
            }
        }
        if (teams[team].control == 2) {
            if (count_absent_teams() >= 4) {
                teams[team].control = 0;
            }
        }
        if (teams[team].control == initial_2) {
            LoadStringA(app_instance, 0x1163, &title_buffer, 0xff);
            the_changed_title = &title_buffer;
            LoadStringA(app_instance, 0x1162, &text_buffer, 0xff);
            changed_message_3 = &text_buffer;
            show_message(main_window, changed_message_3, the_changed_title, 0);
        }
        else {
            draw_picture(teams[team].control + 2, 0x23f, y, 0x10, 0x10, page_button_pictures);
            refresh_area(0x23f, y, 0x25d, y + 0x10);
        }
    }
}
