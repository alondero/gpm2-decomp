// MATCH: exact
// Oracle function at virtual address 0x00474040.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern int panel_y;
extern unsigned char text_buffer;
extern short player_team;
extern int panel_x;
extern int app_instance;
extern char DAT_00717dc0;
extern char DAT_00717dc4;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(int param_1);
int add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int draw_loan_amount_panel(void);
int loan_amount_panel_action(void);
int FUN_00475610(void);
int sprintf();

void show_loan_amount_panel(int param_1)
{
    struct {
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
    } s;
    char local_54 [80];

    page_choice_1 = param_1;
    if (param_1 == 1) {
        LoadStringA(app_instance, 0x2430, &text_buffer, 0xff);
        s.slot0 = &text_buffer;
        open_panel(s.slot0, 0x118, 0xb4, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    else {
        LoadStringA(app_instance, 0x2430, &text_buffer, 0xff);
        s.slot1 = &text_buffer;
        open_panel(s.slot1, 0x118, 0xaa, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    panel_y = 0x82;
    panel_x = panel_y;
    if (param_1 == 1) {
        LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
        s.slot2 = &text_buffer;
        add_panel_control(0, s.slot2, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x225e, &text_buffer, 0xff);
        s.slot3 = &text_buffer;
        add_panel_control(0, s.slot3, 0, 0, 3, 0x61, 1, 0, 0x5000);
    }
    else {
        LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
        s.slot4 = &text_buffer;
        add_panel_control(0, s.slot4, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x225f, &text_buffer, 0xff);
        s.slot5 = &text_buffer;
        add_panel_control(0, s.slot5, 0, 0, 3, 0x6d, 1, 0, 0x5000);
    }
    if (param_1 == 1) {
        sprintf(local_54, &DAT_00717dc0, FUN_00475610());
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, local_54, 0);
    }
    else {
        sprintf(local_54, &DAT_00717dc4, teams[player_team].loan_remaining);
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, local_54, 0);
    }
    show_panel(0);
}
