// MATCH: exact
// Oracle function at virtual address 0x004ee650.

extern unsigned int movie_picture;

void FUN_004ee650(int x, int y, unsigned short param_3, int param_4)
{
    unsigned short *the_ptr;
    int the_odd;
    unsigned char *this_tail;

    param_4 = param_4 << 1;
    the_odd = param_4 & 1;
    param_4 = param_4 >> 1;
    the_ptr = (unsigned short *)(y * 0x140 + x + movie_picture);
    while (--param_4 >= 0) {
        *the_ptr = param_3;
        the_ptr = the_ptr + 1;
    }
    if (the_odd != 0) {
        this_tail = (unsigned char *)the_ptr;
        *this_tail = (unsigned char)param_3;
    }
}
