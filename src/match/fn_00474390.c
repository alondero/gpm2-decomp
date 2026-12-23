// MATCH: exact
// Oracle function at virtual address 0x00474390.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atol
#undef sprintf
#include "window.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern char text_buffer;
extern short player_team;
extern char panel_text;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int draw_loan_details(void);
int change_loan(char pay_back);
int book_payment(unsigned int team, int item, int amount);
int largest_loan(void);
char *money_text(int amount);
char *money_text_2(int amount);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int atol();
int sprintf();

void loan_amount_panel_action(void)
{
    int this_cdc;
    int c114_6;
    unsigned int local_8;
    int cf4_3;
    int c100_4;
    int c124_7;
    char this_text[200];
    int this_c120;
    int loan_remaining_9;
    int ce4_a;
    int avail_6;
    int cfc_n;
    int ce8_2;
    int c110_6;
    int cf8_p;
    int this_ce0;
    int the_cf0;
    int c11c_2;
    int c118_7;
    int c10c_a;
    int this_cec;
    struct {
        unsigned short result;
        unsigned short result_pad;
    } the_record;
    int c104_5;
    int c108_6;

    local_8 = atol((char *)&panel_text + 0x64);
    if (panel_control < 2) {
        if (panel_control == 1) {
            if (page_choice_1 == 0) {
                if (local_8 == 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    this_cdc = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2263, &text_buffer, 0xff);
                    this_ce0 = (int)&text_buffer;
                    show_message(main_window, (char *)this_ce0, (char *)this_cdc, 0);
                    return;
                }
                if ((0 < (int)(teams[player_team].loan_remaining - local_8)) &&
                    ((int)(teams[player_team].loan_remaining - local_8) < 1000)) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    ce4_a = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2398, &text_buffer, 0xff);
                    ce8_2 = (int)&text_buffer;
                    show_message(main_window, (char *)ce8_2, (char *)ce4_a, 0);
                    return;
                }
                unsaved_changes = 1;
                if (teams[player_team].cash < local_8) {
                    local_8 = teams[player_team].cash;
                }
                if (teams[player_team].loan < local_8) {
                    local_8 = teams[player_team].loan;
                }
                if (teams[player_team].loan_remaining < (int)local_8) {
                    local_8 = teams[player_team].loan;
                }
                loan_remaining_9 = teams[player_team].loan_remaining;
                teams[player_team].loan_repay = local_8;
                teams[player_team].loan =
                    teams[player_team].loan - local_8;
                change_loan(1);
                if (0 < teams[player_team].loan_remaining) {
                    LoadStringA(app_instance, 0x2266, &text_buffer, 0xff);
                    this_cec = (int)&text_buffer;
                    sprintf(this_text, (char *)this_cec, money_text(teams[player_team].loan_remaining),
                        teams[player_team].loan_races_left,
                        money_text_2(teams[player_team].loan_instalment));
                }
                else {
                    LoadStringA(app_instance, 0x2265, &text_buffer, 0xff);
                    the_cf0 = (int)&text_buffer;
                    sprintf(this_text, (char *)the_cf0, money_text(loan_remaining_9));
                }
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                cf4_3 = (int)&title_buffer;
                the_record.result = show_message(main_window, this_text, (char *)cf4_3, 4);
                if (the_record.result == 7) {
                    close_panel(0);
                    teams[player_team].loan_borrow = local_8;
                    teams[player_team].loan =
                        teams[player_team].loan + local_8;
                    change_loan(0);
                    return;
                }
                close_panel(0);
                book_payment((int)player_team, 0x19, local_8);
                show_page(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                cf8_p = (int)&title_buffer;
                LoadStringA(app_instance, 0x2267, &text_buffer, 0xff);
                cfc_n = (int)&text_buffer;
                show_message(main_window, (char *)cfc_n, (char *)cf8_p, 0);
                send_mail((int)player_team, 0, 5, 0x15,
                    teams[player_team].loan_repay,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_instalment,
                    teams[player_team].loan_races_left, 0xffffffff);
            }
            else {
                avail_6 = largest_loan();
                if (local_8 == 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    c100_4 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2268, &text_buffer, 0xff);
                    c104_5 = (int)&text_buffer;
                    show_message(main_window, (char *)c104_5, (char *)c100_4, 0);
                    return;
                }
                if ((int)local_8 % 1000 != 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    c108_6 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2269, &text_buffer, 0xff);
                    c10c_a = (int)&text_buffer;
                    show_message(main_window, (char *)c10c_a, (char *)c108_6, 0);
                    return;
                }
                if (avail_6 < local_8) {
                    local_8 = avail_6;
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    c110_6 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x226a, &text_buffer, 0xff);
                    c114_6 = (int)&text_buffer;
                    show_message(main_window, (char *)c114_6, (char *)c110_6, 0);
                    show_panel(0);
                    return;
                }
                unsaved_changes = 1;
                teams[player_team].loan_borrow = local_8;
                teams[player_team].loan =
                    teams[player_team].loan + local_8;
                change_loan(0);
                LoadStringA(app_instance, 0x226b, &text_buffer, 0xff);
                c118_7 = (int)&text_buffer;
                sprintf(this_text, (char *)c118_7, money_text(teams[player_team].loan_remaining),
                    teams[player_team].loan_races_left,
                    money_text_2(teams[player_team].loan_instalment));
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                c11c_2 = (int)&title_buffer;
                the_record.result = show_message(main_window, this_text, (char *)c11c_2, 4);
                if (the_record.result == 7) {
                    teams[player_team].loan_repay = local_8;
                    teams[player_team].loan =
                        teams[player_team].loan - local_8;
                    change_loan(1);
                    return;
                }
                close_panel(0);
                book_payment((int)player_team, 6, local_8);
                show_page(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                this_c120 = (int)&title_buffer;
                LoadStringA(app_instance, 0x2267, &text_buffer, 0xff);
                c124_7 = (int)&text_buffer;
                show_message(main_window, (char *)c124_7, (char *)this_c120, 0);
                send_mail((int)player_team, 0, 5, 0x14,
                    teams[player_team].loan_borrow,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_races_left,
                    teams[player_team].loan_instalment, 0xffffffff);
            }
            draw_loan_details();
            show_area(0x14, 0x14, 0xf0, 0xf9);
            draw_team_bar(1);
        }
        else {
            close_panel(0);
        }
    }
}
