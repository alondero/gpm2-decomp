// MATCH: exact
// Oracle function at virtual address 0x00405410.

int draw_pixel(int x, int y);

void draw_shallow_line(int x, int y, int width, int height, int step)
{
    int jj;
    int mm;
    int pp;

    jj = height * 2;
    mm = jj - width * 2;
    pp = jj - width;
    draw_pixel(x, y);
    while (width-- != 0) {
        if (0 <= pp) {
            y = y + 1;
            pp = pp + mm;
        }
        else {
            pp = pp + jj;
        }
        x = x + step;
        draw_pixel(x, y);
    }
}
