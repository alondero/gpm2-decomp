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
extern char DAT_00717680;
extern char DAT_00717698;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, int *title, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int enable_control(int control, int redraw);
int icon_bar_action(void);
int FUN_00453950(void);
int show_build_facility_panel(void);
int show_sell_facility_panel(void);
int set_controls_on(int first, int last, int on, int style);
int book_payment(unsigned int team, int item, int amount);
unsigned char * money_text(unsigned int amount);
int sprintf();

void facilities_page_action(void)
{
    struct frame {
        int c_f8;
        int c_f4;
        int c_f0;
        int c_ec;
        int c_e8;
        int c_e4;
        int c_e0;
        int c_dc;
        int c_d8;
        int c_d4;
        int control_value;
        int facility;
        char text [200];
    } f;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_00453950();
        break;
    case 2:
        show_build_facility_panel();
        break;
    case 3:
        show_sell_facility_panel();
        break;
    default:
        if (ui_mode == '\n') {
            f.control_value = panel_controls[panel_control].value;
        }
        else {
            f.control_value = page_controls[active_control].value;
        }
        if (f.control_value >= 100) {
            icon_bar_action();
        }
        else {
            if (ui_mode == '\n') {
                f.facility = panel_controls[panel_control].value;
            }
            else {
                f.facility = page_controls[active_control].value;
            }
            if (teams[player_team].facility_state[f.facility] == 0) {
                if (*(unsigned int *)(&DAT_00717680 + f.facility * 4) >
                    teams[player_team].cash) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    f.c_d4 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2419, &text_buffer, 0xff);
                    f.c_d8 = (int)&text_buffer;
                    show_message(main_window, f.c_d8, f.c_d4, 0);
                }
                else {
                    LoadStringA(app_instance, f.facility + 0x1cca, &title_buffer, 0xff);
                    f.c_dc = (int)&title_buffer;
                    LoadStringA(app_instance, 0x1cd5, &text_buffer, 0xff);
                    f.c_e0 = (int)&text_buffer;
                    sprintf(f.text, f.c_e0, f.c_dc, money_text(*(unsigned int *)(&DAT_00717680 + f.facility * 4)), &title_buffer);
                    LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
                    f.c_e4 = (int)&text_buffer;
                    if (show_message(main_window, f.text, f.c_e4, 4) == 6) {
                        book_payment((int)player_team, 0x1b, *(unsigned int *)(&DAT_00717680 + f.facility * 4));
                        if (teams[player_team].cash != 0) {
                            teams[player_team].facility_state[f.facility] = 1;
                            teams[player_team].facility_races_left[f.facility] = 0x10;
                            disable_control(active_control);
                        }
                        show_page(0);
                    }
                }
            }
            else if (teams[player_team].facility_state[f.facility] == 2) {
                LoadStringA(app_instance, f.facility + 0x1cca, &title_buffer, 0xff);
                f.c_e8 = (int)&title_buffer;
                LoadStringA(app_instance, 0x1cdb, &text_buffer, 0xff);
                f.c_ec = (int)&text_buffer;
                sprintf(f.text, f.c_ec, f.c_e8, money_text(*(unsigned int *)(&DAT_00717698 + f.facility * 4)));
                LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
                f.c_f0 = (int)&text_buffer;
                if (show_message(main_window, f.text, f.c_f0, 4) == 6) {
                    book_payment((int)player_team, 0x1c, *(unsigned int *)(&DAT_00717698 + f.facility * 4));
                    teams[player_team].facility_state[f.facility] = 0;
                    set_controls_on(active_control, active_control, 0, 0);
                    enable_control(active_control, 0);
                    show_page(0);
                }
            }
            else {
                LoadStringA(app_instance, 0x1cd4, &title_buffer, 0xff);
                f.c_f4 = (int)&title_buffer;
                LoadStringA(app_instance, 0x2415, &text_buffer, 0xff);
                f.c_f8 = (int)&text_buffer;
                show_message(main_window, f.c_f8, f.c_f4, 0);
            }
        }
        break;
    }
}
