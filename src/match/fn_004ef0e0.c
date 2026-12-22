// MATCH: exact
// Oracle function at virtual address 0x004ef0e0.

int no_key_action();
int FUN_004076e0();
int load_backdrop();
int show_area();
int fade_to_black();
int FUN_004ef140();
int FUN_004ef170();

void draw_title_page()
{
    fade_to_black(no_key_action);
    load_backdrop("gpmtitle.pcx", 4);
    FUN_004ef170();
    show_area(0, 0, 0x280, 0x1cc);
    FUN_004076e0(FUN_004ef140, 0x1b58);
}
