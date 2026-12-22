// MATCH: exact
extern int page_button_pictures;
extern int control_pictures;
extern unsigned char DAT_0067db2a;
extern int graphics_buffer;
int load_file();
void FUN_00525ac0();

void FUN_0051dfa0()
{
    int pp;

    pp = 0;
    control_pictures = page_button_pictures;
    DAT_0067db2a = 0;
    load_file("compicon.edy", graphics_buffer, 0xa000);
    FUN_00525ac0();
}
