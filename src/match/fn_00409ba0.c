// MATCH: exact
// Oracle function at virtual address 0x00409ba0.

extern unsigned char shading;
extern unsigned int framebuffer;

void FUN_00409ba0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    int inner_2;
    int the_outer;
    int this_dead;
    unsigned char *this_ptr;

    this_dead = 0;
    this_ptr = (unsigned char *)framebuffer;
    this_ptr += param_2 * 0x280 + param_1;
    for (the_outer = 0; the_outer < param_4; the_outer++) {
        for (inner_2 = 0; inner_2 < param_3; inner_2++) {
            *this_ptr = (&shading)[param_5 + (unsigned int)*this_ptr];
            this_ptr++;
        }
        this_ptr += 0x280;
        this_ptr -= param_3;
    }
}
