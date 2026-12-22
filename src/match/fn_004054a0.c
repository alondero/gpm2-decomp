// MATCH: exact
// Oracle function at virtual address 0x004054a0.

int draw_pixel(int x, int y);

void FUN_004054a0(int x, int y, int width, int height, int param_5)
{
    int jj;
    int pp;
    int mm;

    jj = width * 2;
    pp = jj - height * 2;
    mm = jj - height;
    draw_pixel(x, y);
    while (height-- != 0) {
        if (0 <= mm) {
            x = x + param_5;
            mm = mm + pp;
        }
        else {
            mm = mm + jj;
        }
        y = y + 1;
        draw_pixel(x, y);
    }
}
