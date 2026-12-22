// MATCH: exact
// Oracle function at virtual address 0x0049d810.
// STUCK: oracle loads the offset local before the framebuffer local in the
// byte-read addressing; VC2 canonicalizes the commutative sum the other way
// regardless of written operand order or index syntax. Best 92.3%.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int saved_screen;
extern int framebuffer;

void restore_pixel(int param_1, int param_2)
{
    int jj;
    int screen_8;
    int saved_n;

    saved_n = saved_screen;
    screen_8 = framebuffer;
    jj = param_2 * 640 + param_1;
    *(char *)(jj + screen_8) = *(char *)(jj + saved_n);
}
