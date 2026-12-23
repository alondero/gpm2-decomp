// MATCH: exact
// Oracle function at virtual address 0x00407ee0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void restore_rows(int top, int bottom)
{
    int source_2;
    int the_rows;
    int the_destination;

    source_2 = saved_screen;
    the_destination = framebuffer;
    the_rows = bottom - top;
    source_2 = top * 0x280 + saved_screen;
    the_destination = top * 0x280 + framebuffer;
    memcpy((void *)the_destination, (void *)source_2, the_rows * 0x280);
}
