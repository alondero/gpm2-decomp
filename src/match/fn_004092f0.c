// MATCH: exact
// Oracle function at virtual address 0x004092f0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int picture_target;
extern int picture_target_start;
extern int framebuffer;

void draw_see_through_picture_checked(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    char unread_8;
    int k;
    int unread_2;
    int the_unread;
    int n;

    the_unread = param_6;
    if (param_1 < 0) {
    }
    else {
        picture_target = framebuffer;
        unread_8 = *(char *)(picture_target);
        picture_target_start = framebuffer;
        if (param_2 < 0) {
        }
        else {
            if (param_4 + param_2 > 0x27f) {
            }
            else {
                if (param_3 < 0) {
                }
                else {
                    if (param_3 + param_5 > 0x1cb) {
                    }
                    else {
                        param_6 += (int)((unsigned int)param_4 * param_1) * param_5;
                        picture_target += param_3 * 0x280 + param_2;
                        unread_2 = picture_target;
                        for (n = 0; n < param_5; n++) {
                            for (k = 0; param_4 > k; k++) {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(picture_target) = *(char *)(param_6);
                                }
                                param_6++;
                                picture_target++;
                            }
                            picture_target -= param_4;
                            picture_target += 0x280;
                        }
                    }
                }
            }
        }
    }
}
