// MATCH: exact
// Oracle function at virtual address 0x0046f8b0.

extern int text_field_left;
extern int text_field_top;
extern int text_field_right;
extern int text_field_bottom;
extern int DAT_006803b0;
extern int DAT_006803b4;
extern int DAT_006803b8;
extern int DAT_006803bc;
extern int text_field_flags;
extern unsigned char DAT_006803c8;
extern unsigned char DAT_006803c9;
extern unsigned char text_field_text;
extern int mouse_x;
extern unsigned char menu_mode;
extern unsigned char ui_mode;
int FUN_00470100(void);
int strcpy();

void FUN_0046f8b0(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int picture, unsigned int text_x, char *text, unsigned int param_8)
{
    text_field_left = left;
    text_field_top = top;
    text_field_right = right;
    text_field_bottom = bottom;
    DAT_006803b0 = text_field_left + 5;
    DAT_006803b4 = picture;
    DAT_006803bc = text_x;
    DAT_006803c8 = 0;
    menu_mode = ui_mode;
    ui_mode = 0xc;
    strcpy(&text_field_text, text);
    DAT_006803b8 = text;
    text_field_flags = param_8 | 0x10;
    DAT_006803c8 = 1;
    mouse_x = text_field_right;
    FUN_00470100();
    DAT_006803c9 = 1;
}
