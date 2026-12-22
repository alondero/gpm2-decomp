// MATCH: exact
// Oracle function at virtual address 0x004eead0.

int FUN_004076e0();
int load_backdrop();
int FUN_004eeb00();

void draw_microprose_logo_page()
{
    load_backdrop("mplogo.pcx", 0);
    FUN_004076e0(FUN_004eeb00, 0xbb8);
}
