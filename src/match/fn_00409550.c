// MATCH: exact
// Oracle function at virtual address 0x00409550.

extern int framebuffer;

void FUN_00409550(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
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
                    this_screen += param_3 * 0x280 + param_2;
                    screen = this_screen;
                    for (j = 0; (param_5 + 0) > j; j++) {
                        for (i = 0; (param_4 + 0) > i; i++) {
                            if (*(unsigned char *)(param_6) == 0xe) {
                                *(char *)(this_screen) = 0xb;
                            }
                            else {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(this_screen) = *(char *)(param_6);
                                }
                            }
                            param_6++;
                            this_screen++;
                        }
                        this_screen -= param_4;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
