// MATCH: exact
// Oracle function at virtual address 0x00409430.

extern int framebuffer;

void FUN_00409430(int logo, int x, int y, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int screen;
        int screen_2;
    } _f;
#pragma pack(pop)

    _f.screen = framebuffer;
    if (x < 0) {
    }
    else {
        if ((param_4 >> 1) + x > 0x27f) {
        }
        else {
            if (y < 0) {
            }
            else {
                if ((param_5 >> 1) + y > 0x1cb) {
                }
                else {
                    param_6 += param_5 * param_4 * logo;
                    _f.screen += y * 0x280 + x;
                    _f.screen_2 = _f.screen;
                    for (_f.i = 0; ((&param_5)[0] + 0) > _f.i; _f.i++) {
                        if ((_f.i & 1) != 0) {
                            param_6 += param_4;
                        }
                        else {
                            for (_f.j = 0; ((&param_4)[0] + 0) > _f.j; _f.j++) {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(_f.screen) = *(char *)(param_6);
                                }
                                param_6++;
                                if ((_f.j & 1) != 0) {
                                    _f.screen++;
                                }
                            }
                            _f.screen -= param_4 >> 1;
                            _f.screen += 0x280;
                        }
                    }
                }
            }
        }
    }
}
