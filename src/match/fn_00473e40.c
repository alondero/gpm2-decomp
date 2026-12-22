// MATCH: exact
// Oracle function at virtual address 0x00473e40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int icon_bar_action(void);
int FUN_004707d0();
int show_loan_amount_panel(int param_1);
int FUN_00475610(void);

void bank_loans_page_action(void)
{
#pragma pack(push, 1)
    struct {
        char * text3;
        char * caption3;
        char * text2;
        char * caption2;
        char * text;
        char * caption;
    } _f;
#pragma pack(pop)

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        FUN_004707d0();
        break;
    case 2:
        if (teams[player_team].loan_remaining != 0) {
            show_loan_amount_panel(0);
        }
        else {
            LoadStringA(app_instance, 0x17ca, &title_buffer, 0xff);
            _f.caption = &title_buffer;
            LoadStringA(app_instance, 0x3acc, &text_buffer, 0xff);
            _f.text = &text_buffer;
            show_message(main_window, _f.text, _f.caption, 0);
        }
        break;
    case 3:
        if (FUN_00475610() < 1) {
            if ((unsigned int)teams[player_team].loan > 0) {
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                _f.caption2 = &title_buffer;
                LoadStringA(app_instance, 0x2397, &text_buffer, 0xff);
                _f.text2 = &text_buffer;
                show_message(main_window, _f.text2, _f.caption2, 0);
            }
            else {
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                _f.caption3 = &title_buffer;
                LoadStringA(app_instance, 0x2396, &text_buffer, 0xff);
                _f.text3 = &text_buffer;
                show_message(main_window, _f.text3, _f.caption3, 0);
            }
        }
        else {
            show_loan_amount_panel(1);
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
