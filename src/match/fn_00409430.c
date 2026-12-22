// MATCH: exact
// Oracle function at virtual address 0x00409430.

extern int framebuffer;

void draw_half_size_picture(int logo, int x, int y, int width, int height, int pictures)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
    if (x < 0) {
    }
    else {
        if ((width >> 1) + x > 0x27f) {
        }
        else {
            if (y < 0) {
            }
            else {
                if ((height >> 1) + y > 0x1cb) {
                }
                else {
                    pictures += height * width * logo;
                    this_screen += y * 0x280 + x;
                    screen = this_screen;
                    for (j = 0; (height + 0) > j; j++) {
                        if ((j & 1) != 0) {
                            pictures += width;
                        }
                        else {
                            for (i = 0; (width + 0) > i; i++) {
                                if (*(unsigned char *)(pictures) != 0) {
                                    *(char *)(this_screen) = *(char *)(pictures);
                                }
                                pictures++;
                                if ((i & 1) != 0) {
                                    this_screen++;
                                }
                            }
                            this_screen -= width >> 1;
                            this_screen += 0x280;
                        }
                    }
                }
            }
        }
    }
}
