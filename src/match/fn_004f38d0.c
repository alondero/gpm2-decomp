// MATCH: exact
// Oracle function at virtual address 0x004f38d0.

#include "supplier.h"
#include "team.h"

extern int page_choice_1;
extern char page_choice_2[];
extern char text_buffer[];
extern short player_team;
extern char panel_text[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_0071b304[];
extern int close_panel();
extern int change_cash();
extern int show_message();
extern int show_page();
extern int money_text();
extern int send_mail();
extern int tyre_contract_length_ok();
extern int tyre_price();
extern int change_price();
extern int send_staff_change();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();
extern int strcat();
extern int strchr();

void agree_tyre_contract(void)
{
    int this_amount;
    int format_7;
    int local_8;
    int entered_l;
    int local_9;
    char this_text[300];
    int this_title;
    int the_price;
    int the_text;
    int title;
    int this_format;

    local_8 = 0;
    entered_l = atoi((int)(panel_text + 0xc8));
    local_9 = tyre_contract_length_ok(player_team, *(int *)page_choice_2, entered_l);
    if (local_9 != 0) {
        if (teams[player_team].tyre_supplier != 5) {
            local_8 = teams[page_choice_1].tyre_races_left * teams[page_choice_1].tyre_cost;
        }
        the_price = tyre_price(*(int *)page_choice_2, entered_l);
        this_amount = atol((int)(panel_text + 0xfa));
        LoadStringA(app_instance, 0x270d, (int)text_buffer, 0xff);
        format_7 = (int)text_buffer;
        sprintf((int)this_text, format_7, entered_l, money_text(this_amount));
        if (teams[player_team].tyre_supplier != 5 && local_8 != 0 && teams[player_team].tyre_races_left > 0) {
            strcat((int)this_text, (int)DAT_0071b304);
            LoadStringA(app_instance, 0x2711, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf(strchr((int)this_text, 0), this_format, money_text(local_8), (int)(tyre_suppliers[teams[page_choice_1].tyre_supplier].name));
        }
        the_price = change_price(the_price, teams[player_team].tyre_haggle, 0x64);
        if ((unsigned int)this_amount >= the_price) {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            title = (int)title_buffer;
            if (show_message(main_window, (int)this_text, title, 1) == 1) {
                if (local_8 != 0) {
                    change_cash(player_team, -local_8);
                }
                teams[player_team].tyre_races = (char)entered_l;
                teams[player_team].tyre_races_left = teams[player_team].tyre_races;
                teams[player_team].tyre_supplier = *(char *)page_choice_2;
                teams[player_team].tyre_cost = this_amount;
                send_mail(player_team, 0, 0xe, 2, teams[player_team].tyre_supplier, -1);
                send_staff_change(player_team, 1, *(int *)page_choice_2, entered_l);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            this_title = (int)title_buffer;
            LoadStringA(app_instance, 0x3aa8, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, this_title, 0);
        }
    }
}
