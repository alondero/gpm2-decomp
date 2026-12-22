// MATCH: exact
// Oracle function at virtual address 0x00524f00.

extern int editor_left_position;
extern int editor_right_position;
extern int mouse_x;
extern int mouse_y;
int find_course_point();
void draw_editor_course();
void show_editor_speeds();

void mark_editor_point(int right_side)
{
    int pp;
    int mm;

    pp = find_course_point(mouse_x, mouse_y);
    if (pp != -1) {
        if (right_side == 0) {
            editor_left_position = pp;
        } else {
            editor_right_position = pp;
        }
        if (editor_right_position < editor_left_position) {
            mm = editor_left_position;
            editor_left_position = editor_right_position;
            editor_right_position = mm;
        }
        draw_editor_course(1);
        show_editor_speeds();
    }
}
