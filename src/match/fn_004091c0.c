// MATCH: exact
// Oracle function at virtual address 0x004091c0.

extern int DAT_006ba6f4;
extern int DAT_006be6e0;
extern int framebuffer;

void draw_picture(int picture, int x, int y, int width, int height, int pictures)
{
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int pictures;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.pictures = pictures;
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
                        _f.local_4 = DAT_006ba6f4;
                        for (_f.i = 0; ((&height)[0] + 0) > _f.i; _f.i++) {
                            for (_f.j = 0; ((&width)[0] + 0) > _f.j; _f.j++) {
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
