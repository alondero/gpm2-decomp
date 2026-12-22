// MATCH: exact
// Oracle function at virtual address 0x00530060.

extern char DAT_0071c770[];
int FUN_004f8bf0();
int palette_is_black();
int no_key_action();
void fade_to_black();
int FUN_005300e0();
int FUN_00530520();
void open_page();
void add_control();
void show_page();

void FUN_00530060()
{
    FUN_004f8bf0();
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    open_page(FUN_005300e0, FUN_00530520, no_key_action);
    add_control(2, DAT_0071c770, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    show_page(0);
}
