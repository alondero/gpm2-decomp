// MATCH: exact
// Oracle function at virtual address 0x00409550.

extern int framebuffer;

void FUN_00409550(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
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
    if (param_2 < 0) {
    }
    else {
        if (param_4 + param_2 > 0x27f) {
        }
        else {
            if (param_3 < 0) {
            }
            else {
                if (param_5 + param_3 > 0x1cb) {
                }
                else {
                    param_6 += param_5 * param_4 * param_1;
                    _f.screen += param_3 * 0x280 + param_2;
                    _f.screen_2 = _f.screen;
                    for (_f.i = 0; ((&param_5)[0] + 0) > _f.i; _f.i++) {
                        for (_f.j = 0; ((&param_4)[0] + 0) > _f.j; _f.j++) {
                            if (*(unsigned char *)(param_6) == 0xe) {
                                *(char *)(_f.screen) = 0xb;
                            }
                            else {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(_f.screen) = *(char *)(param_6);
                                }
                            }
                            param_6++;
                            _f.screen++;
                        }
                        _f.screen -= param_4;
                        _f.screen += 0x280;
                    }
                }
            }
        }
    }
}
