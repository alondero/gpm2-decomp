// MATCH: exact
// Oracle function at virtual address 0x004a8000.

extern int page_choice_1;
extern int scratch_buffer;
extern unsigned char DAT_00718794;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_next_scrutineer(void)
{
    restore_area(page_choice_1, 100, 0x46, 0x3c);
    draw_picture(DAT_00718794, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
    DAT_00718794++;

    if (DAT_00718794 == 6) {
        DAT_00718794 = 0;
    }
    show_area(page_choice_1, 100, 0x46, 0x3c);
}
