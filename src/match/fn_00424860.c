// MATCH: exact
// Oracle function at virtual address 0x00424860.

extern int DAT_00705cf0;
extern int DAT_00715eec;
int load_file();
int no_key_action();
int draw_letter_page();
int letter_page_action();
int open_page();
int add_control();
int show_page();

void show_letter_page()
{
    load_file("handfont.edy", &DAT_00705cf0, 0xe000);
    open_page(draw_letter_page, letter_page_action, no_key_action);
    add_control(0, &DAT_00715eec, 0x23a, 0x199, 2, 0x400d, 0, 5, 0);
    show_page(0);
}
