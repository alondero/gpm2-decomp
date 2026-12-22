// MATCH: exact
// Oracle function at virtual address 0x0046ecc0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;

extern int saved_screen;
extern int framebuffer;

void copy_to_saved_screen(int x, int row, int width, int height)
{
    int screen;
    int the_saved;
    int rr;
    int k;

    the_saved = saved_screen;
    screen = framebuffer;
    k = 0;
    rr = row * 0x280 + x;
    for (; height >= 0; height--) {
        for (k = width; k >= 0; k--) {
            *(char *)(rr + the_saved) = *(char *)(rr + screen);
            rr++;
        }
        rr += 0x27f;
        rr -= -(-width);
    }
}
