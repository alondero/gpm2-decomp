// MATCH: exact
// Oracle function at virtual address 0x004d4f30.

extern unsigned char page_text;
extern unsigned int DAT_00719a14;
extern unsigned char DAT_00719a18;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int atoi();

void FUN_004d4f30(void)
{
    struct {
        unsigned int entered;
        int height;
        int width;
    } s;

    s.width = atoi(&page_text + 0x64);
    s.height = atoi(&page_text + 0x96);
    s.entered = atoi(&page_text + 0xc8);
    fill_area(400, 0xfa, s.width, s.height, 0xe);
    draw_picture(DAT_00719a18, 400, 0xfa, s.width, s.height, DAT_00719a14);
    show_area(400, 0xfa, s.width, s.height);
    DAT_00719a18++;

    if (s.entered <= DAT_00719a18) {
        DAT_00719a18 = 0;
    }
}
