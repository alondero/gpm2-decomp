// MATCH: exact
// Oracle function at virtual address 0x00405530.

extern int glyph_index;
extern int draw_horizontal_line();
extern int draw_vertical_line();
extern int draw_shallow_line();
extern int draw_steep_line();

void draw_line(int left, int top, int right, int bottom, int colour)
{
    int local_1;
    int the_width;
    int this_height;

    glyph_index = colour;
    if (bottom == top) {
        if (right < left) {
            local_1 = left;
            left = right;
            right = local_1;
        }
        draw_horizontal_line(left, top, right - left);
    }
    else {
        if (right == left) {
            if (bottom < top) {
                local_1 = top;
                top = bottom;
                bottom = local_1;
            }
            draw_vertical_line(left, top, bottom - top);
        }
        else {
            if (bottom < top) {
                local_1 = top;
                top = bottom;
                bottom = local_1;
                local_1 = left;
                left = right;
                right = local_1;
            }
            the_width = right - left;
            this_height = bottom - top;
            if (the_width > 0) {
                if (this_height < the_width) {
                    draw_shallow_line(left, top, the_width, this_height, 1);
                }
                else {
                    draw_steep_line(left, top, the_width, this_height, 1);
                }
            }
            else {
                the_width = -the_width;
                if (this_height < the_width) {
                    draw_shallow_line(left, top, the_width, this_height, -1);
                }
                else {
                    draw_steep_line(left, top, the_width, this_height, -1);
                }
            }
        }
    }
}
