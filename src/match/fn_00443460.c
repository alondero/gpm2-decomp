// MATCH: exact
// Oracle function at virtual address 0x00443460.

#include "track.h"
#include "team.h"

extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern unsigned char chosen_circuit;
extern char chosen_country;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_006b6604[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int draw_page_background();
extern int restart_teams_panel();
extern int redraw_circuit();
extern int can_test_at_circuit();
extern int cost_of_testing();
extern int return_to_teams_panel();
extern int show_area();
extern int show_message();
extern int load_car_setup_page();
extern int book_payment();
extern int restore_area();
extern int money_text();
extern int money_text_2();
extern int start_test_session();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void choose_circuit_page_action(void)
{
    int local_8;
    int the_text;
    int format_6;
    int this_title;
    int the_title;
    int text;
    int local_9;
    int this_amount;
    int title_3;
    int local_12;
    char text_9[200];

    local_12 = chosen_circuit;
    local_8 = local_12 % 5 * 0x51 + 0x21;
    local_9 = (local_12 / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 1:
        if (page_context == 0) {
            teams[page_choice_1].home_circuit = (char)chosen_circuit;
            teams[page_choice_1].home_country = chosen_country;
        }
        else {
            this_amount = cost_of_testing(player_team, chosen_circuit);
            if ((unsigned int)teams[player_team].cash >= this_amount) {
                LoadStringA(app_instance, 0x1da6, (int)text_buffer, 0xff);
                format_6 = (int)text_buffer;
                sprintf((int)text_9, format_6, (int)(tracks[chosen_circuit].name), money_text(this_amount), money_text_2(0x7d0));
                LoadStringA(app_instance, 0x1d9c, (int)title_buffer, 0xff);
                title_3 = (int)title_buffer;
                if (show_message(main_window, (int)text_9, title_3, 4) == 6) {
                    book_payment(player_team, 0x15, cost_of_testing(player_team, chosen_circuit));
                    start_test_session(1, chosen_circuit);
                }
            }
            else {
                LoadStringA(app_instance, 0x21ea, (int)title_buffer, 0xff);
                the_title = (int)title_buffer;
                LoadStringA(app_instance, 0x21e9, (int)text_buffer, 0xff);
                text = (int)text_buffer;
                show_message(main_window, text, the_title, 0);
                start_test_session(0, 0);
            }
            return;
        }
    case 2:
        if (page_context == 0) {
            draw_page_background(0x63);
            if (page_choice_2 == 0) {
                restart_teams_panel();
            }
            else {
                return_to_teams_panel();
            }
        }
        else {
            if (circuit_choice_from_setup == 1) {
                page_context = 0;
                setup_is_for_testing = 0;
                load_car_setup_page();
            }
            else {
                start_test_session(0, 0);
            }
        }
        return;
    default:
        if (page_context == 7 && can_test_at_circuit(player_team, active_control - 3) == 0) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            this_title = (int)title_buffer;
            LoadStringA(app_instance, 0x3b33, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            show_message(main_window, the_text, this_title, 0);
            return;
        }
        restore_area(local_8 - 4, local_9 - 4, 0x48, 0x48);
        chosen_circuit = active_control - 3;
        chosen_country = *(char *)(DAT_006b6604 + chosen_circuit * 0x94);
        redraw_circuit(1);
        show_area(local_8 - 4, local_9 - 4, 0x48, 0x48);
        return;
    case 0:
        ;
    }
}
