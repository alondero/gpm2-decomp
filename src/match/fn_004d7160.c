// MATCH: exact
// Oracle function at virtual address 0x004d7160.

extern int page_button_pictures;
extern int control_pictures;
extern unsigned char DAT_00705cf0;
void show_main_page();
void FUN_004b3bb0();
void load_file();
void FUN_004d71a0();

void FUN_004d7160()
{
    show_main_page();
    return;
    FUN_004b3bb0();
    control_pictures = page_button_pictures;
    load_file("handfont.edy", (int)&DAT_00705cf0, 0xe000);
    FUN_004d71a0();
}
