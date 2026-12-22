// MATCH: exact
// Oracle function at virtual address 0x00412720.

extern int framebuffer;
extern int track_picture;
int memcpy();

void FUN_00412720()
{
    int the_screen;
    int this_buffer;

    the_screen = framebuffer;
    this_buffer = track_picture;
    memcpy(this_buffer, the_screen, 0x47b80);
}
