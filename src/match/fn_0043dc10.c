// MATCH: exact
// Oracle function at virtual address 0x0043dc10.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void draw_outline(int x, int y, int width, int height, unsigned int colour)
{
    width = width - 1;
    height = height - 1;
    draw_line(x, y, width + x, y, colour);
    draw_line(x, y, x, height * 1 + y, colour);
    draw_line(width + x, height * 1 + y, x, height * 1 + y, colour);
    draw_line(width + x, height * 1 + y, width + x, y, colour);
}
