// MATCH: exact
// Oracle function at virtual address 0x004ee650.

extern unsigned int DAT_005b03d8;

void FUN_004ee650(int param_1, int param_2, unsigned short param_3, int param_4)
{
    struct {
        unsigned char *tail;
        int odd;
        unsigned short *ptr;
    } frame;

    param_4 = param_4 << 1;
    frame.odd = param_4 & 1;
    param_4 = param_4 >> 1;
    frame.ptr = (unsigned short *)(param_2 * 0x140 + param_1 + DAT_005b03d8);
    while (--param_4 >= 0) {
        *frame.ptr = param_3;
        frame.ptr = frame.ptr + 1;
    }
    if (frame.odd != 0) {
        frame.tail = (unsigned char *)frame.ptr;
        *frame.tail = (unsigned char)param_3;
    }
}
