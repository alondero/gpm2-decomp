// MATCH: exact
// Oracle function at virtual address 0x004771b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char team_names;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
unsigned int change_cash(int team, int amount);
int advance_game(char key);
int draw_team_bar(int redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int add_to_ledger(int team, int item, int amount);
int FUN_004757b0(void);
int FUN_00477030(void);
unsigned int FUN_004777f0(int team, int other_team);
int show_research_menu_page(void);
unsigned char * money_text(unsigned int amount);
int sprintf();

void acquire_technology_page_action(void)
{
    struct frame {
        char *text_2;
        char *title;
        char *text_3;
        char *title_2;
        char *text_4;
        char *title_3;
        char *title_4;
        char *format;
        char *text_5;
        char *title_5;
        char *text_6;
        char *title_6;
        char text[200];
    } f;

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (page_choice_1 == -1) {
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            f.title_6 = &title_buffer;
            LoadStringA(app_instance, 0x1edf, &text_buffer, 0xff);
            f.text_6 = &text_buffer;
            show_message(main_window, f.text_6, f.title_6, 0);
        }
        else if (0 < (int)(unsigned int)teams[player_team].field_0e0) {
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            f.title_5 = &title_buffer;
            LoadStringA(app_instance, 0x1edd, &text_buffer, 0xff);
            f.text_5 = &text_buffer;
            show_message(main_window, f.text_5, f.title_5, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ee0, &text_buffer, 0xff);
            f.format = &text_buffer;
            sprintf(f.text, f.format,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
                money_text((6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000));
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            f.title_4 = &title_buffer;
            if (show_message(main_window, f.text, f.title_4, 4) == 6) {
                add_to_ledger((int)player_team, 0x16,
                    (6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000);
                if ((6 - (unsigned int)teams[page_choice_1].security_adviser) * 10000 <
                    teams[player_team].cash) {
                    change_cash((int)player_team,
                        (6 - (unsigned int)teams[page_choice_1].security_adviser) * -10000);
                    if (FUN_004777f0((int)player_team, page_choice_1) == 0) {
                        LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
                        f.title_3 = &title_buffer;
                        LoadStringA(app_instance, 0x1ee1, &text_buffer, 0xff);
                        f.text_4 = &text_buffer;
                        show_message(main_window, f.text_4, f.title_3, 0);
                        teams[player_team].enquiries =
                            teams[player_team].enquiries |
                            1 << (unsigned char)page_choice_1;
                    }
                    else {
                        LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
                        f.title_2 = &title_buffer;
                        LoadStringA(app_instance, 0x25ee, &text_buffer, 0xff);
                        f.text_3 = &text_buffer;
                        show_message(main_window, f.text_3, f.title_2, 0);
                        show_research_menu_page();
                        return;
                    }
                }
                else {
                    LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
                    f.title = &title_buffer;
                    LoadStringA(app_instance, 0x3b6a, &text_buffer, 0xff);
                    f.text_2 = &text_buffer;
                    show_message(main_window, f.text_2, f.title, 0);
                }
                draw_team_bar(1);
            }
        }
        break;
    case 2:
        FUN_004757b0();
        break;
    default:
        if (((ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) != page_choice_1) && ((ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) < 100)) {
            if (ui_mode == 10) {
                page_choice_1 = panel_controls[panel_control].value;
            }
            else {
                page_choice_1 = page_controls[active_control].value;
            }
            FUN_00477030();
            show_area(0x32, 0x6e, 0x140, 0x100);
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
