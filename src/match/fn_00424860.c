// MATCH: exact
// Oracle function at virtual address 0x00424860.

extern int DAT_00705cf0;
extern int DAT_00715eec;
int load_file();
int no_key_action();
int FUN_004248d0();
int FUN_00424d10();
int open_page();
int add_control();
int show_page();

void FUN_00424860()
{
    load_file("handfont.edy", &DAT_00705cf0, 0xe000);
    open_page(FUN_004248d0, FUN_00424d10, no_key_action);
    add_control(0, &DAT_00715eec, 0x23a, 0x199, 2, 0x400d, 0, 5, 0);
    show_page(0);
}
