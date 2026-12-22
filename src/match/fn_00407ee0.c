// MATCH: exact
// Oracle function at virtual address 0x00407ee0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void restore_rows(int param_1, int param_2)
{
    int source_2;
    int the_rows;
    int the_destination;

    source_2 = saved_screen;
    the_destination = framebuffer;
    the_rows = param_2 - param_1;
    source_2 = param_1 * 0x280 + saved_screen;
    the_destination = param_1 * 0x280 + framebuffer;
    memcpy((void *)the_destination, (void *)source_2, the_rows * 0x280);
}
