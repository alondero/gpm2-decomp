// MATCH: exact
// Oracle function at virtual address 0x004126e0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void save_screen(void)
{
    int source_2;
    int the_destination;

    source_2 = framebuffer;
    the_destination = saved_screen;
    memcpy(the_destination, source_2, 0x47b80);
}
