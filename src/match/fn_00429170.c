// MATCH: exact
// Oracle function at virtual address 0x00429170.

#include "driver.h"
#include "team.h"

extern int page_choice_1;
extern int asking_price;
extern int letter_staff_kind;
extern int offered_driver;
extern int replaced_driver;
extern int letter_subject;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int close_panel();
extern int driver_name();
extern int load_team_drivers_page();
extern int show_illegal_car_letter_page();
extern int driver_can_be_approached();
extern int sign_next_contract();
extern int sign_contract();
extern int next_contract_salary();
extern int show_message();
extern int book_payment();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void signing_panel_action(void)
{
    int the_text;
    int this_title;
    int title;
    int this_format;
    int text;
    int title_3;
    int the_title;
    int format;
    int team_3;
    int this_amount;
    char this_text[352];
    int seat_index;

    if (panel_control == 0) {
        if (driver_can_be_approached(offered_driver) == 0) {
            sign_next_contract();
            LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
            format = (int)text_buffer;
            sprintf((int)this_text, format, driver_name(offered_driver));
            LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            show_message(main_window, (int)this_text, the_title, 0);
            close_panel(4);
            load_team_drivers_page();
            return;
        }
        if ((unsigned int)teams[player_team].cash > asking_price) {
            close_panel(4);
            switch (staff_kind) {
            case 4:
                book_payment(player_team, 0xb, asking_price);
                break;
            case 5:
                book_payment(player_team, 0xc, asking_price);
                break;
            case 6:
                book_payment(player_team, 0xd, asking_price);
                break;
            case 7:
                book_payment(player_team, 0xa, asking_price);
                break;
            case 8:
                if (page_subject != 0xe && drivers[page_choice_1].contract_races_left >= 8) {
                    letter_staff_kind = 8;
                    letter_subject = page_choice_1;
                    show_illegal_car_letter_page(0x48);
                    return;
                }
                book_payment(player_team, 0xe, asking_price);
                break;
            }
            (teams[player_team].dismissals)++;
            sign_contract();
        }
        else {
            close_panel(0);
            LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
            title_3 = (int)title_buffer;
            LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, title_3, 0);
        }
    }
    else {
        if (panel_control == 1) {
            if (page_subject != 0xe) {
                if (driver_can_be_approached(offered_driver) == 0) {
                    close_panel(0);
                    return;
                }
                if (drivers[replaced_driver].contract_races_left == drivers[offered_driver].contract_races_left) {
                    team_3 = drivers[replaced_driver].team;
                    seat_index = drivers[replaced_driver].seat;
                    this_amount = next_contract_salary(team_3, seat_index);
                    if ((unsigned int)teams[team_3].cash > this_amount) {
                        book_payment(team_3, 0xe, this_amount);
                        sign_next_contract();
                        LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
                        this_format = (int)text_buffer;
                        sprintf((int)this_text, this_format, driver_name(offered_driver));
                        LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
                        title = (int)title_buffer;
                        show_message(main_window, (int)this_text, title, 0);
                    }
                    else {
                        LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
                        this_title = (int)title_buffer;
                        LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
                        the_text = (int)text_buffer;
                        show_message(main_window, the_text, this_title, 0);
                    }
                }
                else {
                    close_panel(4);
                    if (drivers[replaced_driver].contract_races_left > drivers[offered_driver].contract_races_left) {
                        show_illegal_car_letter_page(0x4a);
                    }
                    else {
                        show_illegal_car_letter_page(0x49);
                    }
                    return;
                }
            }
            close_panel(0);
        }
        else {
            close_panel(0);
        }
    }
    if (panel_control != 2) {
        load_team_drivers_page();
    }
}
