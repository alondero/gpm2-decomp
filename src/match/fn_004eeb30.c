// MATCH: exact
// Oracle function at virtual address 0x004eeb30.

extern int graphics_buffer;
int load_file();
int no_key_action();
int FUN_004076e0();
int load_backdrop();
int fade_to_black();
int FUN_004eeb90();

void FUN_004eeb30()
{
    fade_to_black(no_key_action);
    load_file("pgmfont.edy", graphics_buffer, 0x2e40);
    load_backdrop("edcom.pcx", 0);
    FUN_004076e0(FUN_004eeb90, 0x1388);
}
