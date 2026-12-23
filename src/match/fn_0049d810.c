// MATCH: exact
// Oracle function at virtual address 0x0049d810.
// STUCK: oracle loads the offset local before the framebuffer local in the
// byte-read addressing; VC2 canonicalizes the commutative sum the other way
// regardless of written operand order or index syntax. Best 92.3%.

extern int saved_screen;
extern int framebuffer;

void restore_pixel(int x, int y)
{
    int screen_8;
    int saved_n;
    int pixel;

    saved_n = saved_screen;
    screen_8 = framebuffer;
    pixel = y * 640 + x;
    *(char *)(pixel + screen_8) = *(char *)(pixel + saved_n);
}
