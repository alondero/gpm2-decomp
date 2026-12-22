// MATCH: exact
// Oracle function at virtual address 0x004a1880.

extern unsigned char DAT_00651110;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void FUN_004a1880(void)
{
    int x;
    int index_2;
    int y;

    index_2 = 0;
    x = 0x17;
    y = 0xac;
    for (; index_2 < 0x10e; index_2 = index_2 + 1) {
        draw_line(x, y, x, 0xb6, (unsigned int)(unsigned char)(&DAT_00651110)[index_2]);
        x = x + 1;
    }
}
