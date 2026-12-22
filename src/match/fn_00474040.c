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
int open_panel(char *title, unsigned int width, unsigned int height, int place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(int flags);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int draw_loan_amount_panel(void);
int loan_amount_panel_action(void);
int largest_loan(void);
int sprintf();

void show_loan_amount_panel(int param_1)
{
    char *this_slot0;
    char *this_slot1;
    char *this_slot2;
    char *this_slot3;
    char *this_slot4;
    char *this_slot5;
    char this_text [80];

    page_choice_1 = param_1;
    if (param_1 == 1) {
        LoadStringA(app_instance, 0x2430, &text_buffer, 0xff);
        this_slot0 = &text_buffer;
        open_panel(this_slot0, 0x118, 0xb4, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    else {
        LoadStringA(app_instance, 0x2430, &text_buffer, 0xff);
        this_slot1 = &text_buffer;
        open_panel(this_slot1, 0x118, 0xaa, 2, (void *)draw_loan_amount_panel, (void *)loan_amount_panel_action);
    }
    panel_y = 0x82;
    panel_x = panel_y;
    if (param_1 == 1) {
        LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
        this_slot2 = &text_buffer;
        add_panel_control(0, this_slot2, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x225e, &text_buffer, 0xff);
        this_slot3 = &text_buffer;
        add_panel_control(0, this_slot3, 0, 0, 3, 0x61, 1, 0, 0x5000);
    }
    else {
        LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
        this_slot4 = &text_buffer;
        add_panel_control(0, this_slot4, 0, 0, 2, 0x6f, 1, 0, 0x4100);
        LoadStringA(app_instance, 0x225f, &text_buffer, 0xff);
        this_slot5 = &text_buffer;
        add_panel_control(0, this_slot5, 0, 0, 3, 0x6d, 1, 0, 0x5000);
    }
    if (param_1 == 1) {
        sprintf(this_text, &DAT_00717dc0, largest_loan());
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, this_text, 0);
    }
    else {
        sprintf(this_text, &DAT_00717dc4, teams[player_team].loan_remaining);
        add_panel_text_field(0x55, 0x46, 0xaa, 0x58, 0, 8, this_text, 0);
    }
    show_panel(0);
}
