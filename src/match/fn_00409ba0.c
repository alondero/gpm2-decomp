// MATCH: exact
// Oracle function at virtual address 0x00409ba0.

extern unsigned char DAT_006bd6e0;
extern unsigned int DAT_006dd4f4;

void FUN_00409ba0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    struct {
        unsigned char *ptr;
        int outer;
        int inner;
        int dead;
    } frame;

    frame.dead = 0;
    frame.ptr = (unsigned char *)DAT_006dd4f4;
    frame.ptr += param_2 * 0x280 + param_1;
    for (frame.outer = 0; frame.outer < param_4; frame.outer++) {
        for (frame.inner = 0; frame.inner < param_3; frame.inner++) {
            *frame.ptr = (&DAT_006bd6e0)[param_5 + (unsigned int)*frame.ptr];
            frame.ptr++;
        }
        frame.ptr += 0x280;
        frame.ptr -= param_3;
    }
}
