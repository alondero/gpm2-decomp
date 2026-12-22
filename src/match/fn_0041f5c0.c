// MATCH: exact
// Oracle function at virtual address 0x0041f5c0.

#include "control.h"

extern char finish_network_transfer[];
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
extern int team_with_next_staff();
extern int draw_recruitment_row();
extern int invent_replacement();
extern int show_staff_offer_page();
extern int show_message();
extern int show_vacancy_panel();
extern int start_network_transfer();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void recruitment_panel_action(void)
{
    int person;
    int text_5;
    int title_m;
    int this_header;
    char unused_1[4];
    int format_2;
    char unused_3[4];
    int local_1;
    int person_2;
    char unused_5[4];
    int row_2;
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
            panel_controls[1].underline_width = 7;
            panel_controls[1].underline_x = 0;
        }
        else {
            LoadStringA(app_instance, 0x12f3, (int)text_buffer, 0xff);
            text_6 = (int)text_buffer;
            strcpy((int)(panel_text + 0x32), text_6);
            panel_controls[1].key = 0x6e;
            panel_controls[1].underline_width = 7;
            panel_controls[1].underline_x = 0;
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
            invent_replacement();
            person = 0x20;
        }
        else {
            person = page_choice_2 + page_choice_1;
        }
        if (team_with_next_staff(staff_kind, person) != 0xe) {
            person = current_year;
            if (page_context != 0xa) {
                person++;
            }
            LoadStringA(app_instance, 0x2009, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)text, format_2, person);
            LoadStringA(app_instance, 0x850, (int)title_buffer, 0xff);
            title_m = (int)title_buffer;
            show_message(main_window, (int)text, title_m, 0);
            return;
        }
        if (network_mode != 0 && person < 0x20) {
            local_1 = 0x47;
            this_header = staff_kind;
            person_2 = person;
            start_network_transfer(0xfe, 0, (int)&this_header, (int)finish_network_transfer);
            return;
        }
        if (person <= 0x20) {
            page_choice_1 = person;
            close_panel(4);
            show_staff_offer_page();
        }
        return;
    default:
        row_2 = page_choice_2 - page_choice_1;
        row_2 = page_choice_2;
        page_choice_2 = panel_control - 4 + page_choice_1;
        page_choice_2 = panel_control - 4;
        if ((page_choice_2 + 0) != row_2) {
            draw_recruitment_row(row_2, 1);
            draw_recruitment_row(page_choice_2, 1);
        }
        return;
    }
}
