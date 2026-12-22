// MATCH: exact
// Oracle function at virtual address 0x0041c8d0.

extern short page_context;
extern char page_text[];
extern char DAT_0069d25e[];
extern char DAT_0069d268[];
extern char DAT_0069eee4[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char unsaved_changes;
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char staff_kind;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int active_control;
extern int advance_game();
extern int leave_staff_pages();
extern int draw_term_values();
extern int set_salary_fields();
extern int draw_assistant_counts();
extern int draw_department_wages();
extern int count_assistants();
extern int find_salary_ranges();
extern int keep_or_restore_assistants();
extern int show_recruitment_panel();
extern int show_salary_panel();
extern int refresh_area();
extern int show_message();
extern int release_control();
extern int icon_bar_action();
extern int next_page_text_field();
extern int take_mechanics_away();
extern int take_designers_away();
extern int take_engineers_away();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();

void staff_page_action(void)
{
    int text_3;
    int title_4;
    int text_2;
    int title_m;
    int title_7;
    int the_text;
    int text;
    int local_8;
    int the_title;
    char this_text[200];
    int format_2;
    int title_8;

    local_8 = 1;
    switch (active_control) {
    case -1:
        draw_term_values();
        refresh_area(0xe1, 0x112, 0x110, 0x11f);
        next_page_text_field(1, 5);
        return;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        return;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        switch (staff_kind) {
        case 4:
            if (*(int *)(DAT_006b3d56 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006b3d56 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 5:
            if (*(int *)(DAT_006ac506 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006ac506 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 6:
            if (*(int *)(DAT_006ad176 + page_subject * 0x4c + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_006ad176 + page_subject * 0x4c + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        case 7:
            if (*(int *)(DAT_0069d268 + page_subject * 0x4e + (6 - active_control) * 4) < atol((int)(page_text + active_control * 0x32)) || (active_control < 5 && *(int *)(DAT_0069d268 + page_subject * 0x4e + (5 - active_control) * 4) > atol((int)(page_text + active_control * 0x32)))) {
                show_salary_panel();
            }
            else {
                set_salary_fields(1);
            }
            break;
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
        switch (staff_kind) {
        case 4:
            if (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xa - active_control) * 2))++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xa - active_control) * 2))++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xa - active_control) * 2))++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xa - active_control) * 2) < 0x32) {
                unsaved_changes = 1;
                (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xa - active_control) * 2))++;
                find_salary_ranges();
                draw_assistant_counts(2);
                draw_department_wages(2);
            }
            break;
        }
        return;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        switch (staff_kind) {
        case 4:
            if (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (count_assistants(player_team, staff_kind) == 1) {
                    release_control();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    the_title = (int)title_buffer;
                    LoadStringA(app_instance, 0x1934, (int)text_buffer, 0xff);
                    text = (int)text_buffer;
                    show_message(main_window, text, the_title, 0x30);
                }
                else {
                    take_designers_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006b3d4c + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (count_assistants(player_team, staff_kind) == 2) {
                    release_control();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    title_4 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1936, (int)text_buffer, 0xff);
                    the_text = (int)text_buffer;
                    show_message(main_window, the_text, title_4, 0x30);
                }
                else {
                    take_engineers_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006ac4fc + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xf - active_control) * 2) > 0) {
                if (count_assistants(player_team, staff_kind) == 3) {
                    release_control();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    title_7 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1937, (int)text_buffer, 0xff);
                    text_2 = (int)text_buffer;
                    show_message(main_window, text_2, title_7, 0x30);
                }
                else {
                    take_mechanics_away(player_team, 0xf - active_control, 1);
                    unsaved_changes = 1;
                    (*(short *)(DAT_006ad16c + page_subject * 0x4c + (0xf - active_control) * 2))--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xf - active_control) * 2) > 0) {
                if (count_assistants(player_team, staff_kind) == 1) {
                    release_control();
                    LoadStringA(app_instance, 0x1935, (int)title_buffer, 0xff);
                    title_8 = (int)title_buffer;
                    LoadStringA(app_instance, 0x1938, (int)text_buffer, 0xff);
                    text_3 = (int)text_buffer;
                    show_message(main_window, text_3, title_8, 0x30);
                }
                else {
                    unsaved_changes = 1;
                    (*(short *)(DAT_0069d25e + page_subject * 0x4e + (0xf - active_control) * 2))--;
                    find_salary_ranges();
                    draw_assistant_counts(2);
                    draw_department_wages(2);
                }
            }
            break;
        }
        return;
    case 0x11:
        keep_or_restore_assistants(staff_kind, page_subject, 2);
    case 0x10:
        leave_staff_pages();
        return;
    case 0x12:
        local_8 = 1;
        if (*(unsigned char *)(DAT_0069eee4 + player_team * 0xe78 + (staff_kind - 4) * 0x34) == 0x21) {
            local_8 = 0;
        }
        if (local_8 == 1) {
            LoadStringA(app_instance, 0x2008, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)this_text, format_2, current_year + 1);
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            title_m = (int)title_buffer;
            show_message(main_window, (int)this_text, title_m, 0);
        }
        else {
            show_recruitment_panel();
        }
        return;
    default:
        icon_bar_action();
        return;
    }
}
