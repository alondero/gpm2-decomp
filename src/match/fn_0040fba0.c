// MATCH: exact
// Oracle function at virtual address 0x0040fba0.

extern int framebuffer;
int memset();

void clear_screen()
{
    memset(framebuffer, 0xa, 0x47b80);
}
