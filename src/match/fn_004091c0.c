// MATCH: exact
// Oracle function at virtual address 0x004091c0.

extern int DAT_006ba6f4;
extern int DAT_006be6e0;
extern int framebuffer;

void draw_picture(int picture, int x, int y, int width, int height, int pictures)
{
    int local_8;
    int the_pictures;
    int i;
    int j;

    the_pictures = pictures;
    if (picture < 0) {
    }
    else {
        DAT_006ba6f4 = framebuffer;
        DAT_006be6e0 = framebuffer;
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
                        DAT_006ba6f4 += y * 0x280 + x;
                        local_8 = DAT_006ba6f4;
                        for (j = 0; (height + 0) > j; j++) {
                            for (i = 0; (width + 0) > i; i++) {
                                if (*(unsigned char *)(pictures) != 0) {
                                    *(char *)(DAT_006ba6f4) = *(char *)(pictures);
                                }
                                pictures++;
                                DAT_006ba6f4++;
                            }
                            DAT_006ba6f4 -= width;
                            DAT_006ba6f4 += 0x280;
                        }
                    }
                }
            }
        }
    }
}
