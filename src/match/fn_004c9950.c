// MATCH: exact
// Oracle function at virtual address 0x004c9950.

extern unsigned char DAT_0069eb30;

int FUN_004c9950(int param_1, int param_2)
{
    struct {
        int count;
        unsigned char *ptr;
    } frame;

    frame.count = 0;
    frame.ptr = &DAT_0069eb30 + param_2 * 0x10 + param_1 * 0xe78 + 0x63c;
    for (; frame.count < 0x10; frame.count++) {
        if (*frame.ptr++ == 0x10) {
            return frame.count - 1;
        }
    }
}
