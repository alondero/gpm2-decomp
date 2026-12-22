// MATCH: exact
// Oracle function at virtual address 0x00470770.

extern int text_field_right;
extern int text_field_bottom;
extern int mouse_x;
extern int mouse_y;
extern unsigned char ui_mode;
int edit_page_text_field(int control);
int place_text_cursor(void);

void edit_field_at_end(int control)
{
    int old_mouse_x;
    unsigned int old_mouse_y;

    old_mouse_x = mouse_x;
    old_mouse_y = mouse_y;
    mouse_x = text_field_right;
    mouse_y = text_field_bottom;
    ui_mode = 0xc;
    edit_page_text_field(control);
    place_text_cursor();
    mouse_x = old_mouse_x;
    mouse_y = old_mouse_y;
}
