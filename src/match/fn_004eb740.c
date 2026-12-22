// MATCH: exact
// Oracle function at virtual address 0x004eb740.

extern unsigned char roll_row;
extern unsigned int roll_y;
extern unsigned char driver_names;
extern unsigned char invented_names;
extern unsigned int graphics_buffer;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void driver_names_roll_step(void)
{
    int counter_k;
    int this_scroll;
    unsigned char *the_row;
    int the_ypos;
    int the_xpos;

    this_scroll = roll_y;
    counter_k = 0;
    the_ypos = 0x32;
    for (; counter_k < 10; counter_k = counter_k + 1) {
        if (this_scroll < 0x32) {
            the_xpos = 0x32;
        }
        else {
            the_xpos = this_scroll;
        }
        if ((0x32 < the_xpos) && (the_xpos < 0x1fe)) {
            restore_area(the_xpos, the_ypos, 0x27e - the_xpos, 0x1e);
            draw_picture(counter_k, the_xpos, the_ypos, 0x80, 0x1e, graphics_buffer);
            if (the_xpos + 0x82 < 0x1fe) {
                if (0 <= (int)((unsigned int)roll_row + counter_k)) {
                    the_row = &driver_names + ((unsigned int)roll_row + counter_k) * 0x15;
                }
                else {
                    the_row = &invented_names + (-(int)((unsigned int)roll_row + counter_k) - 1) * 0x14;
                }
                draw_aligned_text(the_row, the_xpos + 0x82, the_ypos, 10, 0x1fe, 0);
            }
        }
        this_scroll = this_scroll + 0x32;
        the_ypos = the_ypos + 0x23;
    }
    roll_y = roll_y - 10;
    show_area(0x32, 0x32, 0x1d6, 400);
}
