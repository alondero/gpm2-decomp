// MATCH: exact
// Oracle function at virtual address 0x00412760.

extern int saved_screen;
extern int framebuffer;
int memcpy();

void restore_screen()
{
    int saved_2;
    int screen;

    saved_2 = saved_screen;
    screen = framebuffer;
    memcpy(screen, saved_2, 0x47b80);
}
