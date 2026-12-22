// MATCH: exact
// Oracle function at virtual address 0x00412720.

extern int framebuffer;
extern int DAT_0067d820;
int memcpy();

void FUN_00412720()
{
    int the_screen;
    int this_buffer;

    the_screen = framebuffer;
    this_buffer = DAT_0067d820;
    memcpy(this_buffer, the_screen, 0x47b80);
}
