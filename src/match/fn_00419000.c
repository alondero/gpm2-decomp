// MATCH: exact
// Oracle function at virtual address 0x00419000.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"
#include "team.h"

extern int network_mode;
extern int page_choice_1;
extern char unsaved_changes;
extern int asking_price;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char flags);
int load_team_drivers_page(void);
int send_driver_teams(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int book_payment(unsigned int team, int item, int amount);

void termination_panel_action(void)
{
    int the_title;
    int text;
    int title;
    int the_text;
    switch (panel_control) {
    case 0: {
            if (drivers[page_choice_1].seat == 2) {
                LoadStringA(app_instance, 0x12e, &title_buffer, 0xff);
                the_title = (int)&title_buffer;
                LoadStringA(app_instance, 0x2768, &text_buffer, 0xff);
                text = (int)&text_buffer;
                show_message(main_window, text, the_title, 0);
            }
            if (asking_price < (unsigned int)teams[player_team].cash) {
                close_panel(4);
                book_payment((int)player_team, 0xe, asking_price);
                teams[player_team].dismissals++;

                drivers[page_choice_1].team = 0xe;
                drivers[page_choice_1].absence_cause = 0;
                drivers[page_choice_1].absence_races = 0;
                send_driver_teams();
                load_team_drivers_page();
                unsaved_changes = 1;
            }
            else {
                close_panel(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                title = (int)&title_buffer;
                LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
                the_text = (int)&text_buffer;
                show_message(main_window, the_text, title, 0);
            }
        }
        break;
    case 1:
        close_panel(0);
        if (network_mode != 0) {
            show_page(0);
        }
        break;
    }
}
