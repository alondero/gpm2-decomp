// MATCH: exact
// Oracle function at virtual address 0x00409550.

extern int framebuffer;

void draw_highlighted_picture(int picture, int x, int y, int width, int height, int pictures)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
    if (x < 0) {
    }
    else {
        if (width + x > 0x27f) {
        }
        else {
            if (y < 0) {
            }
            else {
                if (height + y > 0x1cb) {
                }
                else {
                    pictures += height * width * picture;
                    this_screen += y * 0x280 + x;
                    screen = this_screen;
                    for (j = 0; height > j; j++) {
                        for (i = 0; width > i; i++) {
                            if (*(unsigned char *)(pictures) == 0xe) {
                                *(char *)(this_screen) = 0xb;
                            }
                            else {
                                if (*(unsigned char *)(pictures) != 0) {
                                    *(char *)(this_screen) = *(char *)(pictures);
                                }
                            }
                            pictures++;
                            this_screen++;
                        }
                        this_screen -= width;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
