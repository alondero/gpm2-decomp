// MATCH: exact
// Oracle function at virtual address 0x00525320.

extern short track_number;
extern int active_control;
extern int panel_control;
extern char ui_mode;
extern char page_text[];
extern int editor_left_position;
extern int editor_right_position;
extern int save_file();
extern int next_page_text_field();
extern int open_race_page();
extern int course_from_picture();
extern int pit_course_from_picture();
extern int draw_editor_course();
extern int show_editor_speeds();
extern int refresh_editor_positions();
extern int atoi();
extern int sprintf();

// Below the declarations, because above them it would change the operand order.
#include "course.h"
#include "control.h"

void track_edit_page_key(void)
{
    int p;
    int entered_9;
    int local_74_a;
    char name_9[100];
    int local_c_g;
    int local_8;
    int counter_9;

    if (active_control == -1) {
        next_page_text_field(1, 2);
    }
    else {
        switch (chosen_value()) {
        case 1:
            open_race_page();
            return;
        case 2:
            entered_9 = course.points[editor_right_position].speed;
            local_74_a = entered_9 - course.points[editor_left_position].speed;
            local_c_g = editor_right_position + 1;
            counter_9 = local_c_g;
            if (local_74_a >= 0 || entered_9 >= 0x35b60) {
                while (course.points[local_c_g].speed >= entered_9 && counter_9 != local_c_g) {
                    local_c_g++;
                    if (course.point_count <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            else {
                while (course.points[local_c_g].speed <= entered_9 && counter_9 != local_c_g) {
                    local_c_g++;
                    if (course.point_count <= local_c_g) {
                        local_c_g = 0;
                    }
                }
            }
            editor_left_position = editor_right_position;
            editor_right_position = local_c_g;
            draw_editor_course(1);
            show_editor_speeds();
            return;
        case 3:
            course_from_picture();
            draw_editor_course(1);
            refresh_editor_positions(1);
            return;
        case 4:
            sprintf((int)name_9, "tracks\\file%d.trd", track_number);
            save_file((int)name_9, (int)&course, 0xf63e);
            return;
        case 5:
        case 6:
            if (chosen_value() == 5) {
                local_c_g = editor_left_position;
            }
            else {
                local_c_g = editor_right_position;
            }
            course.points[local_c_g].heading++;
            if (course.points[local_c_g].heading >= 0x10) {
                course.points[local_c_g].heading = 0;
            }
            refresh_editor_positions(1);
            return;
        case 0x19:
        case 0x1a:
            if (chosen_value() == 0x19) {
                local_c_g = editor_left_position;
            }
            else {
                local_c_g = editor_right_position;
            }
            if (course.points[local_c_g].heading-- == 0) {
                course.points[local_c_g].heading = 0xf;
            }
            refresh_editor_positions(1);
            return;
        case 7:
            entered_9 = atoi((int)(page_text + 0x32));
            course.points[editor_left_position].speed = entered_9;
            return;
        case 8:
            entered_9 = atoi((int)(page_text + 0x64));
            course.points[editor_right_position].speed = entered_9;
            return;
        case 9:
            local_8 = editor_right_position - editor_left_position;
            local_74_a = atoi((int)(page_text + 0x64)) - atoi((int)(page_text + 0x32));
            for (p = 0; local_8 >= p; p++) {
                entered_9 = atoi((int)(page_text + 0x32)) + local_74_a * p / local_8;
                course.points[editor_left_position + p].speed = entered_9;
            }
            return;
        case 0xa:
        case 0xb:
            if (chosen_value() == 0xa) {
                local_c_g = editor_left_position;
            }
            else {
                local_c_g = editor_right_position;
            }
            course.points[local_c_g].field_0a = 1 - course.points[local_c_g].field_0a;
            refresh_editor_positions(1);
            return;
        case 0xc:
            for (local_c_g = 0; course.pit_point_count > local_c_g; local_c_g++) {
                course.pit_points[local_c_g].heading <<= 1;
            }
            for (local_c_g = 0; course.point_count > local_c_g; local_c_g++) {
                course.points[local_c_g].heading <<= 1;
            }
            return;
        case 0xe:
            editor_right_position = course.point_count;
            refresh_editor_positions(1);
            draw_editor_course(1);
            return;
        case 0xf:
        case 0x10:
            if (chosen_value() == 0xf) {
                entered_9 = course.points[editor_left_position].heading;
            }
            else {
                entered_9 = course.points[editor_right_position].heading;
            }
            for (local_c_g = editor_left_position; local_c_g <= editor_right_position; local_c_g++) {
                course.points[local_c_g].heading = entered_9;
            }
            refresh_editor_positions(1);
            return;
        case 0x11:
        case 0x12:
            if (chosen_value() == 0x11) {
                entered_9 = course.points[editor_left_position].field_0a;
            }
            else {
                entered_9 = course.points[editor_right_position].field_0a;
            }
            for (local_c_g = editor_left_position; local_c_g <= editor_right_position; local_c_g++) {
                course.points[local_c_g].field_0a = entered_9;
            }
            refresh_editor_positions(1);
            return;
        case 0x1e:
            pit_course_from_picture();
            return;
        }
    }
}
