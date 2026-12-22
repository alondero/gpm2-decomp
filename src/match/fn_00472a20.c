// MATCH: exact
// Oracle function at virtual address 0x00472a20.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern int unused_0;
extern char insurance_before;
extern char insurance_before_2;
extern char insurance_before_3;
extern char DAT_0069ec20;
extern char DAT_0069ec24;
extern char DAT_0069ec28;
extern char DAT_006adb8b;
extern char unsaved_changes;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
extern char insurance_page_seen;
int advance_game(char key);
int show_main_page(void);
int find_driver(unsigned int team, unsigned int seat);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int icon_bar_action(void);
int toggle_control(int control, int style);
int work_out_insurance(unsigned int team);
int delete_mail_of_kind(int team, int kind);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);

void insurance_page_action(void)
{
    int the_title2;
    int the_text4;
    int the_title3;
    int the_title4;
    int result_2;
    int the_text2;
    int the_text3;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        insurance_page_seen = 0;
        if ((((&DAT_0069ec20)[player_team * 0xe78] != insurance_before) ||
            ((&DAT_0069ec24)[player_team * 0xe78] != insurance_before_2)) ||
            ((&DAT_0069ec28)[player_team * 0xe78] != insurance_before_3)) {
            delete_mail_of_kind((int)player_team, 10);
            send_mail((int)player_team, 0, 10, 0x14, 0xffffffff);
        }
        show_main_page();
        break;
    case 2:
    case 5:
    case 8:
        if (find_driver((int)player_team, (active_control - 2) / 3) != 0) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            the_title2 = (int)&title_buffer;
            LoadStringA(app_instance, 0x223d, &text_buffer, 0xff);
            the_text2 = (int)&text_buffer;
            show_message(main_window, (char *)the_text2, (char *)the_title2, 0);
        }
        break;
    case 3:
    case 6:
    case 9:
        result_2 = find_driver((int)player_team, (active_control + 1) / 5);
        if ((result_2 != 0) && ((char)drivers[result_2 - 1].absence_races != 0)) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            the_title3 = (int)&title_buffer;
            LoadStringA(app_instance, 0x2413, &text_buffer, 0xff);
            the_text3 = (int)&text_buffer;
            show_message(main_window, (char *)the_text3, (char *)the_title3, 0);
        }
        else {
            if ((result_2 != 0) ||
                (((&DAT_0069ec20)[player_team * 0xe78 + ((active_control + 1) / 5) * 4] & 2) == 2)) {
                *(unsigned int *)(&DAT_0069ec20 + (active_control + 1) / 5 * 4 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069ec20 + (active_control + 1) / 5 * 4 + player_team * 0xe78) ^ 2;
                work_out_insurance((int)player_team);
                toggle_control(active_control, 0);
                show_page(0);
                unsaved_changes = 1;
            }
        }
        break;
    case 4:
    case 7:
    case 10:
        result_2 = find_driver((int)player_team, active_control / 5);
        if ((result_2 != 0) && ((char)drivers[result_2 - 1].absence_races != 0)) {
            LoadStringA(app_instance, 0x223e, &title_buffer, 0xff);
            the_title4 = (int)&title_buffer;
            LoadStringA(app_instance, 0x2413, &text_buffer, 0xff);
            the_text4 = (int)&text_buffer;
            show_message(main_window, (char *)the_text4, (char *)the_title4, 0);
        }
        else {
            if ((result_2 != 0) ||
                (((&DAT_0069ec20)[player_team * 0xe78 + (active_control / 5) * 4] & 4) == 4)) {
                *(unsigned int *)(&DAT_0069ec20 + active_control / 5 * 4 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069ec20 + active_control / 5 * 4 + player_team * 0xe78) ^ 4;
                work_out_insurance((int)player_team);
                toggle_control(active_control, 0);
                show_page(0);
                unsaved_changes = 1;
            }
        }
        break;
    default:
        insurance_page_seen = 0;
        if ((((&DAT_0069ec20)[player_team * 0xe78] != insurance_before) ||
            ((&DAT_0069ec24)[player_team * 0xe78] != insurance_before_2)) ||
            ((&DAT_0069ec28)[player_team * 0xe78] != insurance_before_3)) {
            delete_mail_of_kind((int)player_team, 10);
            send_mail((int)player_team, 0, 10, 0x14, 0xffffffff);
            unsaved_changes = 1;
        }
        icon_bar_action();
        break;
    }
}
