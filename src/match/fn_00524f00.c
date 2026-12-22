// MATCH: exact
// Oracle function at virtual address 0x00524f00.

extern int editor_left_position;
extern int editor_right_position;
extern int mouse_x;
extern int mouse_y;
int FUN_00524aa0();
void FUN_00524cf0();
void FUN_00525030();

void FUN_00524f00(int param_1)
{
    int pp;
    int mm;

    pp = FUN_00524aa0(mouse_x, mouse_y);
    if (pp != -1) {
        if (param_1 == 0) {
            editor_left_position = pp;
        } else {
            editor_right_position = pp;
        }
        if (editor_right_position < editor_left_position) {
            mm = editor_left_position;
            editor_left_position = editor_right_position;
            editor_right_position = mm;
        }
        FUN_00524cf0(1);
        FUN_00525030();
    }
}
