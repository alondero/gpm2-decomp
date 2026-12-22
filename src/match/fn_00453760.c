// MATCH: exact
// Oracle function at virtual address 0x00453760.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int page_subject;
extern int main_window;
extern int app_instance;
extern int panel_control;
int close_panel(unsigned char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(unsigned int param_1);
int show_next_engine_panel(void);
int FUN_00452f10(unsigned int param_1, int param_2);
int FUN_004c0fd0(int param_1, int param_2);
int next_event(void);
unsigned int send_mail(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_00504890();

void engine_terms_panel_action(void)
{
    struct {
        int cache2;
        int cache1;
        int saved;
    } f;

    switch (panel_control) {
    case 1:
        close_panel(4);
        show_next_engine_panel();
        break;
    case 0:
        close_panel(0);
        send_mail((int)player_team, 0, 0xe, 6, page_subject, 0xffffffff);
        LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
        f.cache1 = (int)&title_buffer;
        LoadStringA(app_instance, 0x2227, &text_buffer, 0xff);
        f.cache2 = (int)&text_buffer;
        show_message(main_window, f.cache2, f.cache1, 0);
        if (page_context == 10) {
            FUN_004c0fd0((int)player_team, page_subject);
            next_event();
            FUN_00504890((int)player_team, 5, page_subject);
        }
        else {
            teams[player_team].engine_races_left = (unsigned char)page_subject;
            page_choice_2 = (int)player_team;
            page_subject = (unsigned int)teams[player_team].engine;
            show_page(0);
            FUN_00504890((int)player_team, 9, teams[player_team].engine_races_left);
        }
        break;
    default:
        f.saved = page_subject;
        page_subject = panel_control - 2;
        FUN_00452f10(f.saved, 1);
        FUN_00452f10(page_subject, 1);
        break;
    }
}
