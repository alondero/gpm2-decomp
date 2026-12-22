// MATCH: exact
// Oracle function at virtual address 0x00470770.

extern int text_field_right;
extern int text_field_bottom;
extern int mouse_x;
extern int mouse_y;
extern unsigned char ui_mode;
int FUN_0046f490(int control);
int FUN_00470100(void);

void FUN_00470770(int control)
{
    int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    mouse_x = text_field_right;
    mouse_y = text_field_bottom;
    ui_mode = 0xc;
    FUN_0046f490(control);
    FUN_00470100();
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
}
