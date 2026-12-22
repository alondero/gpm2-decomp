// MATCH: exact
// Oracle function at virtual address 0x0040ee70.

extern unsigned char text_colour;
int FUN_0040eec0(int param_1, int redraw);

void FUN_0040ee70(void)
{
    int i;

    text_colour = 0xb;
    for (i = 0; i < 0x2a; i = i + 1) {
        FUN_0040eec0(i, 0);
    }
    text_colour = 10;
}
