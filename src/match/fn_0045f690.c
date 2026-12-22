// MATCH: exact
// Oracle function at virtual address 0x0045f690.

extern char draw_internals_page[];
extern char draw_externals_page[];
extern int network_mode;
extern short page_context;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char DAT_007179f8[];
extern char DAT_007179fc[];
extern int close_panel();
extern int draw_team_bar();
extern int show_message();
extern int draw_car_name_button();
extern int draw_mechanics_bar();
extern int copy_car_plans();
extern int send_car_setup();
extern int reload_part_pictures();
extern int save_or_load();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void copy_plans_panel_action(void)
{
    int local_9;
    int title_9;
    int title_7;
    int control_a;
    int local_13;
    int title_8;
    int text_4;
    int text_3;
    int text_5;
    int local_14;
    int text;
    int title;
    int count_9;
    int the_text;
    int the_title;
    int this_team;
    int c;

    control_a = panel_control;
    local_13 = page_choice_2;
    local_14 = 0;
    close_panel(0);
    if (page_context == 6) {
        this_team = player_team;
        local_13 = 2;
    }
    else {
        this_team = page_choice_1;
    }
    if (control_a != 0) {
        unsaved_changes = 1;
    }
    switch (control_a) {
    case 0:
        draw_car_name_button(1);
        break;
    case 1:
        count_9 = 0;
        local_9 = count_9;
        if (page_context == 6) {
            for (c = 0; c < 3; c++) {
                local_9++;
                if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
                    count_9++;
                }
            }
        }
        else {
            for (c = 0; c < 3; c++) {
                if (c != page_choice_2) {
                    local_9++;
                    if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
                        count_9++;
                    }
                }
            }
        }
        if (count_9 == local_9) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            the_title = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            text = (int)text_buffer;
            show_message(main_window, text, the_title, 0);
        }
        else {
            if (count_9 != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                title = (int)title_buffer;
                LoadStringA(app_instance, 0x3bb0, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                show_message(main_window, the_text, title, 0);
                goto LAB_0045f8ab;
            }
        }
    LAB_0045f8ab:
        ;
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 2:
        switch (local_13) {
        case 0:
            c = 1;
            break;
        case 1:
            c = 0;
            break;
        case 2:
            c = 0;
            break;
        }
        if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            title_7 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            show_message(main_window, text_3, title_7, 0);
        }
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 3:
        switch (local_13) {
        case 0:
            c = 2;
            break;
        case 1:
            c = 2;
            break;
        case 2:
            c = 1;
            break;
        }
        if (copy_car_plans(page_choice_1, page_choice_2, this_team, c) != 0) {
            LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
            title_8 = (int)title_buffer;
            LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
            text_4 = (int)text_buffer;
            show_message(main_window, text_4, title_8, 0);
        }
        local_14 = 1;
        break;
    case 4:
        if (page_context == 6) {
            if (copy_car_plans(page_choice_1, page_choice_2, this_team, 2) != 0) {
                LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
                title_9 = (int)title_buffer;
                LoadStringA(app_instance, 0x3bac, (int)text_buffer, 0xff);
                text_5 = (int)text_buffer;
                show_message(main_window, text_5, title_9, 0);
            }
        }
        else {
            save_or_load(0x100, (int)DAT_007179f8);
        }
        draw_mechanics_bar(0x56, 0x3a, 1);
        break;
    case 5:
        if (save_or_load(0x200, (int)DAT_007179fc) != 0) {
            return;
        }
        else {
            if (network_mode != 0) {
                send_car_setup(0xfe, page_choice_1, page_choice_2);
            }
            local_14 = 1;
        }
        break;
    }
    if (local_14 != 0) {
        reload_part_pictures();
    }
    else {
        if (page_draw == (int)draw_internals_page) {
            draw_mechanics_bar(0x56, 0x3a, 1);
        }
        else {
            if (page_draw == (int)draw_externals_page) {
                draw_mechanics_bar(0x56, 0x3a, 1);
            }
        }
        draw_team_bar(1);
    }
}
