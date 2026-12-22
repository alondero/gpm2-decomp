// MATCH: exact
// Oracle function at virtual address 0x0040b310.

#include "control.h"

extern char mail_count;
extern short page_context;
extern int control_pictures;
extern short player_team;
extern int page_button_pictures;
extern int active_control;
int advance_game(char param_1);
int FUN_0040b450(char param_1, unsigned char param_2);
int next_player_team(void);
int start_time_limit(void);
int show_toolbar_menu_panel(int param_1, unsigned char param_2, unsigned int param_3);
int show_page(unsigned int param_1);
int icon_bar_action(void);
int FUN_00451200(int param_1);
int show_all_news(unsigned int param_1);

void FUN_0040b310(void)
{
    control_pictures = page_button_pictures;
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 10:
    case 0xb:
        show_toolbar_menu_panel(active_control, active_control - 1, FUN_0040b450);
        break;
    case 6:
        page_context = 0;
        show_all_news(0);
        break;
    case 7:
        FUN_00451200(0x1c);
        break;
    case 9:
        FUN_00451200(0x20);
        break;
    case 0xc:
        next_player_team();
        start_time_limit();
        if (*(short *)(&mail_count + player_team * 2) != 0) {
            page_controls[10].pressed_picture = 0xfffffffd;
            page_controls[10].picture = 0xfffffffc;
        }
        else {
            page_controls[10].pressed_picture = 0xffffffff;
            page_controls[10].picture = 0xfffffffe;
        }
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
