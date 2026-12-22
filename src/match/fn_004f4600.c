// MATCH: exact
// Oracle function at virtual address 0x004f4190.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef sprintf
#undef strcat
#undef strchr
#include "supplier.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern char panel_text;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern char DAT_0071b310;
int close_panel(int flags);
unsigned int change_cash(int team, int amount);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
char *money_text(int amount);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
unsigned int change_price(unsigned int price, int percent, unsigned int step);
unsigned int security_price(unsigned int supplier, int races);
unsigned int security_contract_length_ok(unsigned int team, unsigned int param_2, int races);
int send_staff_change(int team, int param_2, int param_3, int param_4);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void agree_security_contract(void)
{
    int this_format;
    int the_entered;
    int the_ccccc;
    char this_text[300];
    unsigned int the_price;
    int this_cccc;
    int format_9;
    int this_title;
    int this_amount;
    unsigned int amount_a;

    this_amount = 0;
    the_entered = atoi(&panel_text + 0xc8);
    if (security_contract_length_ok((int)player_team, page_choice_2, the_entered) != 0) {
        if (teams[page_choice_1].security_adviser != 5) {
            this_amount = (unsigned int)teams[player_team].security_races_left *
                teams[player_team].security_cost;
        }
        the_price = security_price(page_choice_2, the_entered);
        amount_a = atol(&panel_text + 0xfa);
        LoadStringA(app_instance, 0x270d, &text_buffer, 0xff);
        format_9 = (int)&text_buffer;
        sprintf(this_text, format_9, the_entered, money_text(amount_a));
        if (((teams[player_team].security_adviser != 5) && (this_amount != 0)) &&
            (0 < teams[player_team].security_races_left)) {
            strcat(this_text, &DAT_0071b310);
            LoadStringA(app_instance, 0x2711, &text_buffer, 0xff);
            this_format = (int)&text_buffer;
            sprintf((char *)strchr(this_text, 0), this_format, money_text(this_amount),
                (int)(security_firms[(unsigned int)teams[page_choice_1].security_adviser].name));
        }
        the_price = change_price(the_price, (int)teams[player_team].security_haggle, 100);
        if (0 + amount_a >= the_price) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            this_title = (int)&title_buffer;
            if (show_message(main_window, this_text, this_title, 1) == 1) {
                if (this_amount != 0) {
                    change_cash((int)player_team, -this_amount);
                }
                teams[player_team].security_races = (char)the_entered;
                teams[player_team].security_races_left = teams[player_team].security_races;
                teams[player_team].security_adviser = (char)page_choice_2;
                teams[player_team].security_cost = amount_a;
                send_mail((int)player_team, 0, 8, 2, page_choice_2, 0xffffffff);
                send_staff_change((int)player_team, 4, page_choice_2, the_entered);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            this_cccc = (int)&title_buffer;
            LoadStringA(app_instance, 0x3aa8, &text_buffer, 0xff);
            the_ccccc = (int)&text_buffer;
            show_message(main_window, the_ccccc, this_cccc, 0);
        }
    }
}
