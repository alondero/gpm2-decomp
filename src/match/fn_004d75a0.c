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
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int icon_bar_action(void);
int FUN_004d71a0(void);
int show_mail_list_page(void);
int show_mail_message_page(void);
int FUN_004de500(int param_1, int param_2);
int FUN_004de580(int param_1, int param_2, int param_3, int param_4);

void mail_list_page_action(void)
{
    struct frame {
        int gg;
        int ww;
        int local_10;
        int jj;
        int mm;
    } f;

    switch(active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
        f.mm = (int)&title_buffer;
        LoadStringA(app_instance, 0x23a3, &text_buffer, 0xff);
        f.jj = (int)&text_buffer;
        if (show_message(main_window, f.jj, f.mm, 0x34) == 6) {
            unsaved_changes = 1;
            *(unsigned short *)(&mail_count + player_team * 2) = 0;
            show_mail_list_page();
        }
        break;
    case 2:
        FUN_004d71a0();
        break;
    default:
        if (ui_mode == '\n') {
            f.local_10 = panel_controls[panel_control].value;
        }
        else {
            f.local_10 = page_controls[active_control].value;
        }
        if (f.local_10 >= 100) {
            icon_bar_action();
        }
        else {
            page_choice_1 = active_control - 2;
            page_choice_2 = FUN_004de500((int)player_team, page_choice_1);
            if (page_choice_2 == 0) {
                LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
                f.ww = (int)&title_buffer;
                LoadStringA(app_instance, 0x9f8, &text_buffer, 0xff);
                f.gg = (int)&text_buffer;
                show_message(main_window, f.gg, f.ww, 0x30);
            }
            else {
                page_choice_3 = FUN_004de580((int)player_team, page_choice_1, 0xffffffff, 1);
                show_mail_message_page();
            }
        }
        break;
    }
}
