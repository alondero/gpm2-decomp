// MATCH: exact
// Oracle function at virtual address 0x004eead0.

int call_after();
int load_backdrop();
int FUN_004eeb00();

void draw_microprose_logo_page()
{
    load_backdrop("mplogo.pcx", 0);
    call_after(FUN_004eeb00, 0xbb8);
}
