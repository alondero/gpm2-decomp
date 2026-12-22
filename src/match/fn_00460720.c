// MATCH: exact
// Oracle function at virtual address 0x00460720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char facility_build_costs;
extern char facility_sale_values;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, int *title, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int enable_control(int control, int redraw);
int icon_bar_action(void);
int leave_car_pages(void);
int show_build_facility_panel(void);
int show_sell_facility_panel(void);
int set_controls_on(int first, int last, int on, int style);
int book_payment(unsigned int team, int item, int amount);
unsigned char * money_text(unsigned int amount);
int sprintf();

void facilities_page_action(void)
{
    int this_c_f8;
    int c_f4_3;
    int c_f0_4;
    int the_c_ec;
    int c_e8_3;
    int c_e4_4;
    int c_e0_4;
    int c_dc_2;
    int c_d8_2;
    int the_c_d4;
    int control_value_7;
    int the_facility;
    char this_text[200];

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_car_pages();
        break;
    case 2:
        show_build_facility_panel();
        break;
    case 3:
        show_sell_facility_panel();
        break;
    default:
        if (ui_mode == '\n') {
            control_value_7 = panel_controls[panel_control].value;
        }
        else {
            control_value_7 = page_controls[active_control].value;
        }
        if (control_value_7 >= 100) {
            icon_bar_action();
        }
        else {
            if (ui_mode == '\n') {
                the_facility = panel_controls[panel_control].value;
            }
            else {
                the_facility = page_controls[active_control].value;
            }
            if (teams[player_team].facility_state[the_facility] == 0) {
                if (*(unsigned int *)(&facility_build_costs + the_facility * 4) >
                    teams[player_team].cash) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    the_c_d4 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
                    c_d8_2 = (int)&text_buffer;
                    show_message(main_window, c_d8_2, the_c_d4, 0);
                }
                else {
                    LoadStringA(app_instance, the_facility + 0x1cca, &title_buffer, 0xff);
                    c_dc_2 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x1cd5, &text_buffer, 0xff);
                    c_e0_4 = (int)&text_buffer;
                    sprintf(this_text, c_e0_4, c_dc_2, money_text(*(unsigned int *)(&facility_build_costs + the_facility * 4)), &title_buffer);
                    LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
                    c_e4_4 = (int)&text_buffer;
                    if (show_message(main_window, this_text, c_e4_4, 4) == 6) {
                        book_payment((int)player_team, 0x1b, *(unsigned int *)(&facility_build_costs + the_facility * 4));
                        if (teams[player_team].cash != 0) {
                            teams[player_team].facility_state[the_facility] = 1;
                            teams[player_team].facility_races_left[the_facility] = 0x10;
                            disable_control(active_control);
                        }
                        show_page(0);
                    }
                }
            }
            else if (teams[player_team].facility_state[the_facility] == 2) {
                LoadStringA(app_instance, the_facility + 0x1cca, &title_buffer, 0xff);
                c_e8_3 = (int)&title_buffer;
                LoadStringA(app_instance, 0x1cdb, &text_buffer, 0xff);
                the_c_ec = (int)&text_buffer;
                sprintf(this_text, the_c_ec, c_e8_3, money_text(*(unsigned int *)(&facility_sale_values + the_facility * 4)));
                LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
                c_f0_4 = (int)&text_buffer;
                if (show_message(main_window, this_text, c_f0_4, 4) == 6) {
                    book_payment((int)player_team, 0x1c, *(unsigned int *)(&facility_sale_values + the_facility * 4));
                    teams[player_team].facility_state[the_facility] = 0;
                    set_controls_on(active_control, active_control, 0, 0);
                    enable_control(active_control, 0);
                    show_page(0);
                }
            }
            else {
                LoadStringA(app_instance, 0x1cd4, &title_buffer, 0xff);
                c_f4_3 = (int)&title_buffer;
                LoadStringA(app_instance, 0x2415, &text_buffer, 0xff);
                this_c_f8 = (int)&text_buffer;
                show_message(main_window, this_c_f8, c_f4_3, 0);
            }
        }
        break;
    }
}
