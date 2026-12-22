// MATCH: exact
// Oracle function at virtual address 0x004f28d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern short player_team;
extern char DAT_006dfa30;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_0071b2e4;
unsigned int change_cash(int param_1, int param_2);
int advance_game(char param_1);
int show_main_page(void);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(unsigned int param_1);
int icon_bar_action(void);
char *money_text(int param_1);
int next_event(void);
int show_supplier_offer_panel(unsigned int param_1);
void FUN_00504890(int param_1, int param_2, int param_3, int param_4);
int sprintf();
int strcat();
int strchr();

void security_contract_page_action(void)
{
    struct {
        char *prompt_format;
        char *name_format;
        char *cost_format;
        int value;
        char text[100];
        int cost;
    } frame;

    switch (active_control) {
    case 0:
        if (page_context != 10) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else {
            show_main_page();
        }
        break;
    default:
        if (ui_mode == '\n') {
            frame.value = panel_controls[panel_control].value;
        }
        else {
            frame.value = page_controls[active_control].value;
        }
        if (frame.value < 100) {
            if (ui_mode == '\n') {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            if (page_choice_2 == 5) {
                if (teams[player_team].security_adviser != 5) {
                    frame.cost = (unsigned int)teams[player_team].security_races_left *
                        teams[player_team].security_cost;
                    if (frame.cost != 0) {
                        if (0 < teams[player_team].security_races_left) {
                            LoadStringA(app_instance, 0x22f0, &text_buffer, 0xff);
                            frame.cost_format = &text_buffer;
                            sprintf(frame.text, frame.cost_format, money_text(frame.cost),
                                &DAT_006dfa30 + (unsigned int)teams[page_choice_1].security_adviser * 0x24);
                            strcat(frame.text, &DAT_0071b2e4);
                            LoadStringA(app_instance, 0x22ef, &text_buffer, 0xff);
                            frame.name_format = &text_buffer;
                            sprintf(strchr(frame.text, 0), frame.name_format,
                                &DAT_006dfa30 + (unsigned int)teams[page_choice_1].security_adviser * 0x24);
                            LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
                            frame.prompt_format = &text_buffer;
                            if (show_message(main_window, frame.text, frame.prompt_format, 1) == 2) {
                                return;
                            }
                            else {
                                change_cash((int)player_team, -frame.cost);
                                FUN_00504890((int)player_team, 4, 5, 0);
                            }
                        }
                    }
                }
                teams[player_team].security_adviser = 5;
                show_page(0);
            }
            else {
                show_supplier_offer_panel(4);
            }
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
