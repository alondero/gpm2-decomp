// MATCH: exact
// Oracle function at virtual address 0x004d75a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char mail_count;
extern short page_context;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char unsaved_changes;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int leave_office_pages(void);
int show_mail_list_page(void);
int show_mail_message_page(void);
int count_mail_of_kind(int team, int kind);
int next_mail_of_kind(int team, int kind, int start, int step);

void mail_list_page_action(void)
{
    int this_text;
    int title_a;
    int the_text;
    int this_control_value;
    int the_title;

    switch(active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
        title_a = (int)&title_buffer;
        LoadStringA(app_instance, 0x23a3, &text_buffer, 0xff);
        this_text = (int)&text_buffer;
        if (show_message(main_window, this_text, title_a, 0x34) == 6) {
            unsaved_changes = 1;
            *(unsigned short *)(&mail_count + player_team * 2) = 0;
            show_mail_list_page();
        }
        break;
    case 2:
        leave_office_pages();
        break;
    default:
        if (ui_mode == '\n') {
            this_control_value = panel_controls[panel_control].value;
        }
        else {
            this_control_value = page_controls[active_control].value;
        }
        if (this_control_value >= 100) {
            icon_bar_action();
        }
        else {
            page_choice_1 = active_control - 2;
            page_choice_2 = count_mail_of_kind((int)player_team, page_choice_1);
            if (page_choice_2 == 0) {
                LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
                the_title = (int)&title_buffer;
                LoadStringA(app_instance, 0x9f8, &text_buffer, 0xff);
                the_text = (int)&text_buffer;
                show_message(main_window, the_text, the_title, 0x30);
            }
            else {
                page_choice_3 = next_mail_of_kind((int)player_team, page_choice_1, 0xffffffff, 1);
                show_mail_message_page();
            }
        }
        break;
    }
}
