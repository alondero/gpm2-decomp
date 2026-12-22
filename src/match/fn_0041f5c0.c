// MATCH: exact
// Oracle function at virtual address 0x0041f5c0.

#include "control.h"

extern char DAT_00502670[];
extern int network_mode;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern char panel_text[];
extern char title_buffer[];
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern short current_year;
extern int show_panel();
extern int close_panel();
extern int FUN_0041d4d0();
extern int FUN_0041ec30();
extern int FUN_0041fa00();
extern int show_staff_offer_page();
extern int show_message();
extern int show_vacancy_panel();
extern int start_network_transfer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void recruitment_panel_action(void)
{
    int local_8;
    int text_5;
    int title_m;
    int this_header;
    char unused_1[4];
    int format_2;
    char unused_3[4];
    int local_1;
    int local_2;
    char unused_5[4];
    int local_12;
    char text[200];
    int text_6;

    switch (panel_control) {
    case 0:
        close_panel(0);
        if (page_context == 0xa) {
            show_vacancy_panel();
        }
        return;
    case 1:
        panel_controls[1].key = 0x70;
        if (page_choice_1 == 0) {
            LoadStringA(app_instance, 0x23fa, (int)text_buffer, 0xff);
            text_5 = (int)text_buffer;
            strcpy((int)(panel_text + 0x32), text_5);
            panel_controls[1].field_30 = 7;
            panel_controls[1].field_34 = 0;
        }
        else {
            LoadStringA(app_instance, 0x12f3, (int)text_buffer, 0xff);
            text_6 = (int)text_buffer;
            strcpy((int)(panel_text + 0x32), text_6);
            panel_controls[1].key = 0x6e;
            panel_controls[1].field_30 = 7;
            panel_controls[1].field_34 = 0;
        }
        page_choice_1 = 0x10 - page_choice_1;
        if (page_choice_1 != 0) {
            page_choice_2 = -1;
        }
        else {
            page_choice_2 = 0;
        }
        show_panel(0);
        return;
    case 2:
        if (page_choice_2 == -1 && page_choice_1 == 0) {
            FUN_0041fa00();
            local_8 = 0x20;
        }
        else {
            local_8 = page_choice_2 + page_choice_1;
        }
        if (FUN_0041d4d0(staff_kind, local_8) != 0xe) {
            local_8 = current_year;
            if (page_context != 0xa) {
                local_8++;
            }
            LoadStringA(app_instance, 0x2009, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)text, format_2, local_8);
            LoadStringA(app_instance, 0x850, (int)title_buffer, 0xff);
            title_m = (int)title_buffer;
            show_message(main_window, (int)text, title_m, 0);
            return;
        }
        if (network_mode != 0 && local_8 < 0x20) {
            local_1 = 0x47;
            this_header = staff_kind;
            local_2 = local_8;
            start_network_transfer(0xfe, 0, (int)&this_header, (int)DAT_00502670);
            return;
        }
        if (local_8 <= 0x20) {
            page_choice_1 = local_8;
            close_panel(4);
            show_staff_offer_page();
        }
        return;
    default:
        local_12 = page_choice_2 - page_choice_1;
        local_12 = page_choice_2;
        page_choice_2 = panel_control - 4 + page_choice_1;
        page_choice_2 = panel_control - 4;
        if ((page_choice_2 + 0) != local_12) {
            FUN_0041ec30(local_12, 1);
            FUN_0041ec30(page_choice_2, 1);
        }
        return;
    }
}
