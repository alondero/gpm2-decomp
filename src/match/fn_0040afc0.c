// MATCH: exact
// Oracle function at virtual address 0x0040afc0.

extern int unused_0;
extern unsigned int framebuffer;

void swap_menu_colours(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom)
{
    int y;
    int j;
    int pointer_6;
    int this_base;

    this_base = framebuffer;
    for (y = top; y < (bottom + sizeof(char) - 1); y = y + 1) {
        for (j = left; j < right; j = j + 1) {
            pointer_6 = y * 5 * 0x80 + this_base + j;
            if (*(unsigned char *)pointer_6 == 0x3f) {
                *(unsigned char *)pointer_6 = 0xe;
            }
            else if (*(unsigned char *)pointer_6 == 0xe) {
                *(unsigned char *)pointer_6 = 0x3f;
            }
            else if (*(unsigned char *)pointer_6 == 10) {
                *(unsigned char *)pointer_6 = 0xb;
            }
            else if (*(unsigned char *)pointer_6 == 0xb) {
                *(unsigned char *)pointer_6 = 10;
            }
        }
    }
}
