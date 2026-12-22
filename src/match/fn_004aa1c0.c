// MATCH: exact
// Oracle function at virtual address 0x004aa1c0.

extern int common_button_pictures;
extern int control_pictures;
extern int DAT_00718c78;
int no_key_action();
int open_page();
int add_control();
int show_page();
int draw_failed_to_qualify_page();
int failed_to_qualify_page_action();

void show_failed_to_qualify_page()
{
    control_pictures = common_button_pictures;
    open_page(draw_failed_to_qualify_page, failed_to_qualify_page_action, no_key_action);
    add_control(2, &DAT_00718c78, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    show_page(0);
}
