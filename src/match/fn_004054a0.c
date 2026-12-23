// MATCH: exact
// Oracle function at virtual address 0x004054a0.

int draw_pixel(int x, int y);

void draw_steep_line(int x, int y, int width, int height, int step)
{
    int straight_step;
    int diagonal_step;
    int error;

    straight_step = width * 2;
    diagonal_step = straight_step - height * 2;
    error = straight_step - height;
    draw_pixel(x, y);
    while (height-- != 0) {
        if (0 <= error) {
            x = x + step;
            error = error + diagonal_step;
        }
        else {
            error = error + straight_step;
        }
        y = y + 1;
        draw_pixel(x, y);
    }
}
