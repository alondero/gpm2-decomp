// MATCH: exact
// Oracle function at virtual address 0x004092f0.

extern int picture_target;
extern int picture_target_start;
extern int framebuffer;

void draw_see_through_picture_checked(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int local_c;
        int local_8;
        char local_4;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    _f.local_c = param_6;
    if (param_1 < 0) {
    }
    else {
        picture_target = framebuffer;
        _f.local_4 = *(char *)(picture_target);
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
                    if (((&param_3)[0]) + param_5 > 0x1cb) {
                    }
                    else {
                        param_6 += (int)((unsigned int)param_4 * param_1) * param_5;
                        picture_target += param_3 * 0x280 + param_2;
                        _f.local_8 = picture_target;
                        for (_f.i = 0; _f.i < param_5; _f.i++) {
                            for (_f.j = 0; ((&param_4)[0] + 0) > _f.j; _f.j++) {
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
