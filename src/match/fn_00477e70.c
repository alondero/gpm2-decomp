// MATCH: exact
// Oracle function at virtual address 0x00477e70.

extern int page_button_pictures;
int load_file();
int FUN_00477ea0();

void FUN_00477e70()
{
    load_file("radgfx.edy", page_button_pictures, 0x1388);
    FUN_00477ea0();
}
