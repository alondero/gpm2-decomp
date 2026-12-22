// MATCH: exact
// Oracle function at virtual address 0x00467c90.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int fill_area(int x, int y, int width, int height, int colour);

void FUN_00467c90(int x, int y, int width, int height, unsigned int colour,
    unsigned int colour_2, int param_7, int param_8, int param_9, int param_10)
{
    int local_8;
    int the_width;

    local_8 = param_9 - param_7;
    param_8 = param_8 - param_7;
    if (local_8 == 0) {
        local_8 = 1;
    }
    if (param_9 == 0) {
        param_9 = 1;
    }
    if (param_8 < 0) {
        param_8 = 0;
    }
    else if (param_9 < param_8) {
        param_8 = param_9;
    }
    the_width = ((param_8 + 0) * width) / local_8;
    if (param_10 != 0) {
        fill_area(x, y, width, height, colour);
    }
    fill_area(x, y, the_width, height, colour_2);
    draw_bevel(x, y, width + x, height + y, 10, 10, 0);
    draw_line(x + the_width, y, x + the_width, height + y, 10);
}
