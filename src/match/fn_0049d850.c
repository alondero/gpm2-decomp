// MATCH: exact
// Oracle function at virtual address 0x0049d850.

extern unsigned int saved_screen;
extern unsigned int framebuffer;

extern int saved_screen;
extern int framebuffer;

void restore_area(int p1, int row, int width, int height)
{
    int dd;
    int nn;
    int rr;
    int ii;

    dd = saved_screen;
    nn = framebuffer;
    ii = 0;
    rr = row * 0x280 + p1;
    for (; height >= 0; height--) {
        for (ii = width; ii >= 0; ii--) {
            *(char *)(rr + nn) = *(char *)(rr + dd);
            rr++;
        }
        rr += 0x27f;
        rr -= -(-width);
    }
}
