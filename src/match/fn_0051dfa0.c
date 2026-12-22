// MATCH: exact
extern int page_button_pictures;
extern int control_pictures;
extern unsigned char race_page_open;
extern int graphics_buffer;
int load_file();
void FUN_00525ac0();

void FUN_0051dfa0()
{
    int pp;

    pp = 0;
    control_pictures = page_button_pictures;
    race_page_open = 0;
    load_file("compicon.edy", graphics_buffer, 0xa000);
    FUN_00525ac0();
}
