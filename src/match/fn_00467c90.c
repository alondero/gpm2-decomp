// MATCH: exact
// Oracle function at virtual address 0x00467c90.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int fill_area(int x, int y, int width, int height, int colour);

void draw_range_bar(int x, int y, int width, int height, unsigned int colour,
    unsigned int colour_2, int first, int value, int last, int flags)
{
    int local_8;
    int the_width;

    local_8 = last - first;
    value = value - first;
    if (local_8 == 0) {
        local_8 = 1;
    }
    if (last == 0) {
        last = 1;
    }
    if (value < 0) {
        value = 0;
    }
    else if (last < value) {
        value = last;
    }
    the_width = ((value + 0) * width) / local_8;
    if (flags != 0) {
        fill_area(x, y, width, height, colour);
    }
    fill_area(x, y, the_width, height, colour_2);
    draw_bevel(x, y, width + x, height + y, 10, 10, 0);
    draw_line(x + the_width, y, x + the_width, height + y, 10);
}
