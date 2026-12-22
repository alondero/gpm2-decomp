// MATCH: exact
// Oracle function at virtual address 0x0046f8b0.

extern int text_field_left;
extern int text_field_top;
extern int text_field_right;
extern int text_field_bottom;
extern int text_field_text_x;
extern int text_field_text_y;
extern int text_field_target;
extern int text_field_length;
extern int text_field_flags;
extern unsigned char text_field_overtype;
extern unsigned char text_field_is_fresh;
extern unsigned char text_field_text;
extern int mouse_x;
extern unsigned char menu_mode;
extern unsigned char ui_mode;
int place_text_cursor(void);
int strcpy();

void open_text_field(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int picture, unsigned int text_x, char *text, unsigned int flags)
{
    text_field_left = left;
    text_field_top = top;
    text_field_right = right;
    text_field_bottom = bottom;
    text_field_text_x = text_field_left + 5;
    text_field_text_y = picture;
    text_field_length = text_x;
    text_field_overtype = 0;
    menu_mode = ui_mode;
    ui_mode = 0xc;
    strcpy(&text_field_text, text);
    text_field_target = text;
    text_field_flags = flags | 0x10;
    text_field_overtype = 1;
    mouse_x = text_field_right;
    place_text_cursor();
    text_field_is_fresh = 1;
}
