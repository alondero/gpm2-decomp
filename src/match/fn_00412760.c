// MATCH: exact
// Oracle function at virtual address 0x00412760.

extern int saved_screen;
extern int framebuffer;
int memcpy();

void restore_screen()
{
    int aa;
    int nn;

    aa = saved_screen;
    nn = framebuffer;
    memcpy(nn, aa, 0x47b80);
}
