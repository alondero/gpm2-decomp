// MATCH: exact
// Oracle function at virtual address 0x004eead0.

int call_after();
int load_backdrop();
int leave_microprose_logo();

void draw_microprose_logo_page()
{
    load_backdrop("mplogo.pcx", 0);
    call_after(leave_microprose_logo, 0xbb8);
}
