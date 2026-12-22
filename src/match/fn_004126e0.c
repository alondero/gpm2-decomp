// MATCH: exact
// Oracle function at virtual address 0x004126e0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void save_screen(void)
{
    struct {
        int destination;
        int source;
    } s;

    s.source = framebuffer;
    s.destination = saved_screen;
    memcpy(s.destination, s.source, 0x47b80);
}
