// MATCH: exact
// Oracle function at virtual address 0x00409430.

extern int framebuffer;

void FUN_00409430(int logo, int x, int y, int param_4, int param_5, int param_6)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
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
                    this_screen += y * 0x280 + x;
                    screen = this_screen;
                    for (j = 0; (param_5 + 0) > j; j++) {
                        if ((j & 1) != 0) {
                            param_6 += param_4;
                        }
                        else {
                            for (i = 0; (param_4 + 0) > i; i++) {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(this_screen) = *(char *)(param_6);
                                }
                                param_6++;
                                if ((i & 1) != 0) {
                                    this_screen++;
                                }
                            }
                            this_screen -= param_4 >> 1;
                            this_screen += 0x280;
                        }
                    }
                }
            }
        }
    }
}
